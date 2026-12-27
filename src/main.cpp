#include "NKWindow/NKMain.h"
#include "NKWindow/Core/NkWindow.h"
#include "NKWindow/Core/NkWindowConfig.h"
#include "NKEvent/NkEventSystem.h"
#include "NKEvent/NkWindowEvent.h"
#include "NKLogger/NkLog.h"
#include "NKMath/NkFunctions.h"
#include "NKTime/NkChrono.h"

#include "NKRHI/Core/NkDeviceFactory.h"
#include "NKRenderer/NkRenderer.h"
#include "NKRenderer/Tools/Render2D/NkRender2D.h"
#include "NKRenderer/Tools/Text/NkTextRenderer.h"

#include "NKXR/NKXR.h"
#include "NKAudio/NkAudio.h"

// Windows peut definir "interface" comme mot reserve : on le retire avant les en-tetes de l'equipe.
#ifdef interface
#undef interface
#endif

#include "piece/Piece.h"
#include "interaction/interaction.hpp"
#include "interaction/deplacement.hpp"
#include "interface/panneau.hpp"

using namespace nkentseu;
using namespace nkentseu::renderer;
namespace nkxr = nkentseu::xr;
namespace aud = nkentseu::audio;
namespace inter = projet::interaction;
namespace ui = projet::panneau;

static void ConfigureAppData(NkAppData &d) { d.appName = "MaChambreVR"; }
NK_REGISTER_ENTRY_APPDATA_UPDATER(ConfigureAppData)

namespace {

        struct Panneau {
                float32 x, y, l, h;
        };

        // Ce que la scene dessine a chaque image.
        struct Contexte {
                const inter::SceneObjets *objets = nullptr;
                ui::PanneauAide panneau;
                bool panneauLisible = false;
                NkVec3f decalage{ 0.f, 0.f, 0.f };
                bool cibleValide = false;
                NkVec3f cible{ 0.f, 0.f, 0.f };
                NkString survol;
        };

        constexpr float32 kProche = 0.05f;

        constexpr bool kVsync = false;
        constexpr uint32 kMaxMesures = 4000;
        constexpr uint64 kEchauffement = 30;
        constexpr float64 kBudget90HzMs = 11.1;

        struct Mesures {
                float64 ms[kMaxMesures];
                uint32 n;
                void Ajouter(float64 v) {
                        if (n < kMaxMesures) ms[n++] = v;
                }
        };
        Mesures gPeriode = {};
        Mesures gTravail = {};
        Mesures gDessin = {};

        void Rapport(const char *nom, Mesures &m, float64 budgetMs) {
                if (m.n < 2) {
                        logger.Infof("[MESURE] %s : pas assez d'images mesurees (%u)\n", nom, (unsigned)m.n);
                        return;
                }
                for (uint32 i = 1; i < m.n; ++i) {
                        const float64 v = m.ms[i];
                        uint32 j = i;
                        while (j > 0 && m.ms[j - 1] > v) {
                                m.ms[j] = m.ms[j - 1];
                                --j;
                        }
                        m.ms[j] = v;
                }
                uint32 depasse = 0;
                for (uint32 i = 0; i < m.n; ++i) {
                        if (m.ms[i] > budgetMs) ++depasse;
                }
                logger.Infof("[MESURE] %s : %u images ; mediane %.3f ms ; p99 %.3f ms ; max %.3f ms ; au-dessus de %.1f ms : %u\n",
                                         nom, (unsigned)m.n, (double)m.ms[m.n / 2], (double)m.ms[(m.n * 99) / 100],
                                         (double)m.ms[m.n - 1], (double)budgetMs, (unsigned)depasse);
        }

        // Conversions entre le repere de la piece (ce fichier) et celui de l'equipe (Franck).
        inter::Vec3 VersEquipe(const NkVec3f &m) {
                return { piece::EquipeX(m.x, m.z), m.y, piece::EquipeZ(m.x, m.z) };
        }

        inter::Vec3 DirVersEquipe(const NkVec3f &d) {
                return { d.z, d.y, d.x };
        }

        NkVec3f DepuisEquipe(const inter::Vec3 &e) {
                return NkVec3f(piece::PieceX(e.x, e.z), e.y, piece::PieceZ(e.x, e.z));
        }

        NkVec3f VersOeil(const nkxr::NkXrView &vue, const NkVec3f &monde) {
                return vue.orientation.Conjugate() * (monde - vue.position);
        }

        NkVec2f Projeter(const nkxr::NkXrView &vue, const Panneau &p, const NkVec3f &local) {
                const float32 tx = local.x / -local.z;
                const float32 ty = local.y / -local.z;
                const float32 gauche = math::NkTan(vue.fov.angleLeft), droite = math::NkTan(vue.fov.angleRight);
                const float32 haut = math::NkTan(vue.fov.angleUp), bas = math::NkTan(vue.fov.angleDown);
                const float32 u = (tx - gauche) / (droite - gauche);
                const float32 v = (haut - ty) / (haut - bas);
                return { p.x + u * p.l, p.y + v * p.h };
        }

        bool CouperAuPanneau(const Panneau &p, NkVec2f &a, NkVec2f &b) {
                const float32 dx = b.x - a.x, dy = b.y - a.y;
                const float32 pk[4] = { -dx, dx, -dy, dy };
                const float32 qk[4] = { a.x - p.x, p.x + p.l - a.x, a.y - p.y, p.y + p.h - a.y };
                float32 t0 = 0.f, t1 = 1.f;
                for (int32 i = 0; i < 4; ++i) {
                        if (pk[i] == 0.f) {
                                if (qk[i] < 0.f) return false;
                                continue;
                        }
                        const float32 t = qk[i] / pk[i];
                        if (pk[i] < 0.f) { if (t > t1) return false; if (t > t0) t0 = t; }
                        else { if (t < t0) return false; if (t < t1) t1 = t; }
                }
                const NkVec2f debut = { a.x + dx * t0, a.y + dy * t0 };
                b = { a.x + dx * t1, a.y + dy * t1 };
                a = debut;
                return true;
        }

        // Trace un segment dont les extremites sont DEJA exprimees dans le repere de l'oeil.
        void SegmentLocal(NkRender2D *r2d, const nkxr::NkXrView &vue, const Panneau &p, NkVec3f la, NkVec3f lb,
                                          const NkVec4f &couleur) {
                const bool aDevant = la.z <= -kProche, bDevant = lb.z <= -kProche;
                if (!aDevant && !bDevant) return;
                if (!aDevant || !bDevant) {
                        const float32 t = (-kProche - la.z) / (lb.z - la.z);
                        const NkVec3f coupe = { la.x + (lb.x - la.x) * t, la.y + (lb.y - la.y) * t, -kProche };
                        if (!aDevant) la = coupe; else lb = coupe;
                }
                NkVec2f ea = Projeter(vue, p, la), eb = Projeter(vue, p, lb);
                if (CouperAuPanneau(p, ea, eb)) r2d->DrawLine(ea, eb, couleur, 2.f);
        }

        void Segment(NkRender2D *r2d, const nkxr::NkXrView &vue, const Panneau &p, const NkVec3f &a, const NkVec3f &b,
                                 const NkVec4f &couleur) {
                SegmentLocal(r2d, vue, p, VersOeil(vue, a), VersOeil(vue, b), couleur);
        }

        void Quad(NkRender2D *r2d, const nkxr::NkXrView &vue, const Panneau &p, const NkVec3f &a, const NkVec3f &b,
                          const NkVec3f &c, const NkVec3f &d, const NkVec4f &couleur) {
                Segment(r2d, vue, p, a, b, couleur);
                Segment(r2d, vue, p, b, c, couleur);
                Segment(r2d, vue, p, c, d, couleur);
                Segment(r2d, vue, p, d, a, couleur);
        }

        // Boite filaire centree en c, demi-dimensions hx, hy, hz (repere de la piece).
        // Les 8 coins sont ramenes dans le repere de l'oeil UNE seule fois ; les 12 aretes reutilisent ces points.
        void Boite(NkRender2D *r2d, const nkxr::NkXrView &vue, const Panneau &p, const NkVec3f &c, float32 hx,
                           float32 hy, float32 hz, const NkVec4f &couleur) {
                NkVec3f l[8];
                for (int32 i = 0; i < 8; ++i)
                        l[i] = VersOeil(vue, NkVec3f(c.x + ((i & 1) ? hx : -hx), c.y + ((i & 2) ? hy : -hy),
                                                                                 c.z + ((i & 4) ? hz : -hz)));
                const int32 bits[3] = { 1, 2, 4 };
                for (int32 i = 0; i < 8; ++i)
                        for (int32 k = 0; k < 3; ++k)
                                if (!(i & bits[k])) SegmentLocal(r2d, vue, p, l[i], l[i | bits[k]], couleur);
        }

        void DessinerOeil(NkRender2D *r2d, NkTextRenderer *texte, NkFontHandle police,
                          const nkxr::NkXrView &vueBrute, const Panneau &p, const Contexte &ctx) {
                // La teleportation decale le monde : on decale la vue de la meme quantite.
                nkxr::NkXrView vue = vueBrute;
                vue.position = vue.position + ctx.decalage;

                r2d->FillRect({ p.x, p.y, p.l, p.h }, { 0.06f, 0.07f, 0.10f, 1.f });

                const float32 x0 = -piece::kLargeur * 0.5f, x1 = piece::kLargeur * 0.5f;
                const float32 z0 = -piece::kLongueur * 0.5f, z1 = piece::kLongueur * 0.5f;
                const float32 yh = piece::kHauteur;
                const NkVec4f mur = { 0.75f, 0.75f, 0.80f, 1.f };
                const NkVec4f ouverture = { 0.40f, 0.75f, 0.95f, 1.f };
                const NkVec4f metre = { 0.95f, 0.60f, 0.20f, 1.f };

                Quad(r2d, vue, p, { x0, 0.f, z0 }, { x1, 0.f, z0 }, { x1, 0.f, z1 }, { x0, 0.f, z1 }, mur);
                Quad(r2d, vue, p, { x0, yh, z0 }, { x1, yh, z0 }, { x1, yh, z1 }, { x0, yh, z1 }, mur);
                Segment(r2d, vue, p, { x0, 0.f, z0 }, { x0, yh, z0 }, mur);
                Segment(r2d, vue, p, { x1, 0.f, z0 }, { x1, yh, z0 }, mur);
                Segment(r2d, vue, p, { x1, 0.f, z1 }, { x1, yh, z1 }, mur);
                Segment(r2d, vue, p, { x0, 0.f, z1 }, { x0, yh, z1 }, mur);

                const float32 fx0 = x0 + piece::kFenetreCoin, fx1 = fx0 + piece::kFenetreL;
                const float32 fy0 = piece::kFenetreBas, fy1 = fy0 + piece::kFenetreH;
                Quad(r2d, vue, p, { fx0, fy0, z0 }, { fx1, fy0, z0 }, { fx1, fy1, z0 }, { fx0, fy1, z0 }, ouverture);

                const float32 px0 = x0 + piece::kPorteCoin, px1 = px0 + piece::kPorteL;
                Quad(r2d, vue, p, { px0, 0.f, z1 }, { px1, 0.f, z1 }, { px1, piece::kPorteH, z1 },
                         { px0, piece::kPorteH, z1 }, ouverture);

                const float32 xm = x1 - 0.10f;
                Segment(r2d, vue, p, { xm, 0.01f, -1.5f }, { xm, 0.01f, -0.5f }, metre);
                for (int32 i = 0; i <= 10; ++i) {
                        const float32 z = -1.5f + 0.1f * (float32)i;
                        const float32 longueur = (i % 10 == 0) ? 0.12f : 0.06f;
                        Segment(r2d, vue, p, { xm, 0.01f, z }, { xm - longueur, 0.01f, z }, metre);
                }

                // Source sonore : petite croix orange au centre de la fenetre.
                {
                        const NkVec4f son = { 1.f, 0.55f, 0.10f, 1.f };
                        const float32 sx = piece::kSonX, sy = piece::kSonY, sz = piece::kSonZ + 0.02f;
                        Segment(r2d, vue, p, { sx - 0.08f, sy, sz }, { sx + 0.08f, sy, sz }, son);
                        Segment(r2d, vue, p, { sx, sy - 0.08f, sz }, { sx, sy + 0.08f, sz }, son);
                }

                // Objets (description de Franck, repere de l'equipe).
                if (ctx.objets != nullptr) {
                        for (const inter::ObjetInteractif &o : ctx.objets->Objets()) {
                                const NkVec3f c = DepuisEquipe(o.position);
                                NkVec4f couleur = { 0.45f, 0.85f, 0.45f, 1.f };
                                if (o.saisi) couleur = { 1.f, 0.90f, 0.20f, 1.f };
                                else if (o.id == ctx.survol) couleur = { 1.f, 1.f, 1.f, 1.f };
                                Boite(r2d, vue, p, c, o.dimensions.profondeur * 0.5f, o.dimensions.hauteur * 0.5f,
                                          o.dimensions.largeur * 0.5f, couleur);
                        }
                }

                // Panneau d'aide : cadre et texte projetes pour chaque oeil.
                {
                        const NkVec3f c = DepuisEquipe(ctx.panneau.position);
                        const float32 hl = ctx.panneau.largeur * 0.5f, hh = ctx.panneau.hauteur * 0.5f;
                        const NkVec4f couleur = ctx.panneauLisible ? NkVec4f{ 0.30f, 0.90f, 0.60f, 1.f }
                                                                   : NkVec4f{ 0.50f, 0.50f, 0.55f, 1.f };
                        Quad(r2d, vue, p, { c.x - hl, c.y - hh, c.z }, { c.x + hl, c.y - hh, c.z },
                                 { c.x + hl, c.y + hh, c.z }, { c.x - hl, c.y + hh, c.z }, couleur);
                        if (texte != nullptr && police.IsValid() && ctx.panneauLisible && ctx.panneau.lignes.Size() > 0) {
                                const NkVec3f local[4] = {
                                        VersOeil(vue, { c.x - hl, c.y - hh, c.z }),
                                        VersOeil(vue, { c.x + hl, c.y - hh, c.z }),
                                        VersOeil(vue, { c.x + hl, c.y + hh, c.z }),
                                        VersOeil(vue, { c.x - hl, c.y + hh, c.z })
                                };
                                bool devant = true;
                                for (int32 i = 0; i < 4; ++i)
                                        if (local[i].z > -kProche) devant = false;
                                if (devant) {
                                        const NkVec2f coins[4] = {
                                                Projeter(vue, p, local[0]), Projeter(vue, p, local[1]),
                                                Projeter(vue, p, local[2]), Projeter(vue, p, local[3])
                                        };
                                        float32 gauche = coins[0].x, droite = coins[0].x;
                                        float32 haut = coins[0].y, bas = coins[0].y;
                                        for (int32 i = 1; i < 4; ++i) {
                                                if (coins[i].x < gauche) gauche = coins[i].x;
                                                if (coins[i].x > droite) droite = coins[i].x;
                                                if (coins[i].y < haut) haut = coins[i].y;
                                                if (coins[i].y > bas) bas = coins[i].y;
                                        }
                                        if (gauche < p.x + 8.f) gauche = p.x + 8.f;
                                        if (droite > p.x + p.l - 8.f) droite = p.x + p.l - 8.f;
                                        if (haut < p.y + 8.f) haut = p.y + 8.f;
                                        if (bas > p.y + p.h - 8.f) bas = p.y + p.h - 8.f;
                                        const float32 largeurTexte = droite - gauche;
                                        const float32 hauteurLigne = (bas - haut) / (float32)ctx.panneau.lignes.Size();
                                        if (largeurTexte > 0.f && hauteurLigne > 0.f) {
                                                for (usize i = 0; i < ctx.panneau.lignes.Size(); ++i) {
                                                        const NkString &ligne = ctx.panneau.lignes[i];
                                                        float32 taille = hauteurLigne * 0.62f;
                                                        NkVec2f mesure = texte->CalcTextSize(ligne.CStr(), police, taille);
                                                        const float32 largeurMax = largeurTexte > 12.f ? largeurTexte - 12.f : largeurTexte;
                                                        if (mesure.x > largeurMax && mesure.x > 0.f) {
                                                                taille *= largeurMax / mesure.x;
                                                                mesure = texte->CalcTextSize(ligne.CStr(), police, taille);
                                                        }
                                                        const NkVec2f position = {
                                                                gauche + (largeurTexte - mesure.x) * 0.5f,
                                                                haut + (float32)i * hauteurLigne + (hauteurLigne - mesure.y) * 0.5f
                                                        };
                                                        texte->DrawText(position, ligne.CStr(), police, taille, 0xF4F8FFFF);
                                                }
                                        }
                                }
                        }
                }

                // Point vise au sol (destination de la teleportation).
                if (ctx.cibleValide) {
                        const NkVec4f cyan = { 0.20f, 0.95f, 0.95f, 1.f };
                        const NkVec3f c = ctx.cible;
                        Segment(r2d, vue, p, { c.x - 0.15f, 0.01f, c.z }, { c.x + 0.15f, 0.01f, c.z }, cyan);
                        Segment(r2d, vue, p, { c.x, 0.01f, c.z - 0.15f }, { c.x, 0.01f, c.z + 0.15f }, cyan);
                }

                r2d->DrawRect({ p.x, p.y, p.l, p.h }, { 0.5f, 0.5f, 0.55f, 1.f }, 1.f);
        }

        uint64 LireImages(const NkEntryState &state) {
                for (usize i = 0; i + 1 < state.args.Size(); ++i) {
                        uint64 n = 0;
                        if (state.args[i] == "--images" && state.args[i + 1].ToUInt64(n)) return n;
                }
                return 0;
        }

        // Option de lancement sans valeur, par exemple --un-oeil.
        bool LireOption(const NkEntryState &state, const char *nom) {
                for (usize i = 0; i < state.args.Size(); ++i) {
                        if (state.args[i] == nom) return true;
                }
                return false;
        }

}

int nkmain(const NkEntryState &state) {
        const uint64 imagesMax = LireImages(state);
        // Mesure de S4 : avec --un-oeil, seul l'oeil gauche est dessine (l'autre moitie reste vide).
        const bool unOeil = LireOption(state, "--un-oeil");

        NkWindowConfig cfg;
        cfg.title = "MaChambreVR (NKXR + NKRenderer)";
        cfg.width = 960;
        cfg.height = 480;
        cfg.centered = true;
        cfg.vsync = kVsync;
        NkWindow fenetre(cfg);
        if (!fenetre.IsValid()) {
                logger.Errorf("[MaChambreVR] la fenetre n'a pas pu s'ouvrir\n");
                return 1;
        }

        nkxr::NkXrSessionDesc xd;
        xd.window = &fenetre;
        nkxr::NkXrApplyEnvOverrides(xd);
        nkxr::NkXrSession *session = nkxr::NkXrSession::Create(xd);
        if (session == nullptr) {
                logger.Errorf("[MaChambreVR] la session XR a ete refusee\n");
                return 2;
        }

        // Actions : l'application declare des intentions, le backend les lie au materiel.
        nkxr::NkXrActionSet actions;
        nkxr::NkXrActionDesc desc;
        desc.name = "viser";
        desc.type = nkxr::NkXrActionType::NK_XR_ACTION_POSE;
        desc.usage = nkxr::NkXrActionUsage::NK_XR_USAGE_AIM_POSE;
        const nkxr::NkXrActionHandle hVisee = actions.CreateAction(desc);
        desc.name = "selectionner";
        desc.type = nkxr::NkXrActionType::NK_XR_ACTION_BOOL;
        desc.usage = nkxr::NkXrActionUsage::NK_XR_USAGE_SELECT;
        const nkxr::NkXrActionHandle hSelect = actions.CreateAction(desc);
        desc.name = "attraper";
        desc.usage = nkxr::NkXrActionUsage::NK_XR_USAGE_GRAB;
        const nkxr::NkXrActionHandle hGrab = actions.CreateAction(desc);
        if (!session->AttachActionSet(actions)) logger.Errorf("[MaChambreVR] les actions n'ont pas pu etre attachees\n");

        NkDeviceInitInfo devInit{};
        devInit.surface = fenetre.GetSurfaceDesc();
        devInit.width = fenetre.GetSize().x;
        devInit.height = fenetre.GetSize().y;
        NkIDevice *device = NkDeviceFactory::CreateAutoDetect(devInit);
        if (device == nullptr) {
                logger.Errorf("[MaChambreVR] aucune API graphique disponible\n");
                nkxr::NkXrSession::Destroy(session);
                return 3;
        }
        NkRenderer *rEcran = NkRenderer::Create(device, NkRendererConfig::For2D(devInit.api, devInit.width, devInit.height));
        if (rEcran == nullptr || !rEcran->Initialize()) {
                logger.Errorf("[MaChambreVR] le renderer n'a pas pu s'initialiser\n");
                nkxr::NkXrSession::Destroy(session);
                NkDeviceFactory::Destroy(device);
                return 4;
        }
        logger.Infof("[MaChambreVR] API graphique : %s ; systeme XR : %s ; vsync : %s ; yeux dessines : %s\n",
                                 NkGraphicsApiName(devInit.api), session->GetSystemInfo().systemName, kVsync ? "oui" : "non",
                                 unOeil ? "un seul (gauche)" : "deux");
        NkTextRenderer *textePanneau = rEcran->GetTextRenderer();
        const NkFontHandle policePanneau = textePanneau != nullptr ? textePanneau->GetDefaultFont() : NkFontHandle::Null();

        // Son place : un bruit rose en boucle, genere dans le code, qui sort de la fenetre (HRTF).
        // L'ecouteur reste fixe a l'origine, regardant vers -z ; c'est la position de la source qui est
        // recalculee a chaque image dans le repere de la tete (comme VersOeil pour les yeux).
        aud::AudioEngine &moteurSon = aud::AudioEngine::Instance();
        aud::AudioSample echantillonSon;
        aud::AudioHandle voixSon = aud::AUDIO_HANDLE_INVALID;
        bool sonMoteurPret = false;
        bool sonEchantillonPret = false;
        bool sonActif = false;
        {
                aud::AudioEngineConfig cfgSon;
                cfgSon.enableHrtf = true;
                if (moteurSon.Initialize(cfgSon)) {
                        sonMoteurPret = true;
                        const bool hrtf = moteurSon.GenerateSyntheticHrtf();
                        moteurSon.SetListenerPosition(0.f, 0.f, 0.f);
                        moteurSon.SetListenerOrientation(0.f, 0.f, -1.f, 0.f, 1.f, 0.f);
                        echantillonSon = aud::AudioGenerator::GenerateNoise(2.0f, aud::WaveformType::NOISE_PINK);
                        sonEchantillonPret = true;
                        aud::VoiceParams vp;
                        vp.volume = 0.5f;
                        vp.looping = true;
                        vp.source3d.position[0] = 0.f;
                        vp.source3d.position[1] = 0.f;
                        vp.source3d.position[2] = -1.f;
                        vp.source3d.positional = true;
                        vp.source3d.useDoppler = false;
                        vp.source3d.useHrtf = hrtf;
                        vp.source3d.minDistance = 0.5f;
                        vp.source3d.maxDistance = 8.0f;
                        vp.source3d.rolloffFactor = 1.0f;
                        voixSon = moteurSon.Play(echantillonSon, vp);
                        sonActif = (voixSon != aud::AUDIO_HANDLE_INVALID);
                        logger.Infof("[SON] moteur pret ; hrtf : %s ; voix : %s ; source en x %.2f y %.2f z %.2f\n",
                                                 hrtf ? "oui" : "non", sonActif ? "oui" : "non", (double)piece::kSonX,
                                                 (double)piece::kSonY, (double)piece::kSonZ);
                } else {
                        logger.Errorf("[SON] le moteur audio n'a pas pu demarrer\n");
                }
        }

        // Objets decrits par Franck dans assets/objets/*.nko.
        inter::SceneObjets objets;
        {
                const char *chemins[] = { "assets/objets", "../assets/objets", "../../assets/objets" };
                NkString erreur;
                bool chargees = false;
                for (const char *chemin : chemins) {
                        if (objets.ChargerDepuisDossier(chemin, erreur)) { chargees = true; break; }
                }
                if (chargees)
                        logger.Infof("[OBJETS] %u objets charges\n", (unsigned)objets.Objets().Size());
                else
                        logger.Errorf("[OBJETS] chargement impossible : %s\n", erreur.CStr());
        }
        const inter::SaisieObjets saisie;
        const inter::TeleportationParPointage teleportation;

        Contexte ctx;
        ctx.objets = &objets;
        ctx.panneau = ui::CreerPanneauAccueil();
        logger.Infof("[PANNEAU] %s\n", ui::TexteDuPanneau(ctx.panneau).CStr());

        const float32 demi = (float32)devInit.width * 0.5f;
        const Panneau panneaux[nkxr::NK_XR_EYE_COUNT] = { { 0.f, 0.f, demi, (float32)devInit.height },
                                                          { demi, 0.f, demi, (float32)devInit.height } };
        nkxr::NkXrView vues[nkxr::NK_XR_EYE_COUNT];
        uint64 image = 0, vuesLocalisees = 0;
        NkChrono chronoPeriode;
        NkChrono chronoTravail;
        NkChrono chronoDessin;
        bool tourne = true;

        bool objetTenu = false;
        NkString idTenu;
        float32 distanceSaisie = 1.f;
        int32 sourceVisee = -1;
        while (tourne && fenetre.IsOpen()) {
                const NkElapsedTime periode = chronoPeriode.Reset();
                if (image >= kEchauffement) gPeriode.Ajouter(periode.ToMilliseconds());

                NkEvent *ev = nullptr;
                while (NkEvents().PollEvent(ev)) {
                        if (ev->As<NkWindowCloseEvent>() != nullptr) tourne = false;
                }
                nkxr::NkXrEvent xe;
                while (session->PollEvent(xe)) {
                        if (xe.type == nkxr::NkXrEventType::NK_XR_EVENT_STATE_CHANGED &&
                                xe.state == nkxr::NkXrSessionState::NK_XR_STATE_READY)
                                session->Begin();
                }
                if (!tourne) break;

                bool vuesOk = false;
                nkxr::NkXrFrameState fs;
                const bool xrImage = session->WaitFrame(fs);
                (void)chronoTravail.Reset();
                if (xrImage) {
                        session->BeginFrame();
                        const nkxr::NkXrSpace scene(nkxr::NkXrSpaceType::NK_XR_SPACE_STAGE);
                        vuesOk = session->LocateViews(scene, fs.predictedDisplayTime, vues);
                        if (vuesOk) {
                                ++vuesLocalisees;

                                // --- Interaction ---
                                session->SyncActions();
                                nkxr::NkXrActionStateBool sSelect, sGrab;
                                session->GetActionStateBool(hSelect, sSelect);
                                session->GetActionStateBool(hGrab, sGrab);

                                const NkVec3f tete = (vues[0].position + vues[1].position) * 0.5f;
                                nkxr::NkXrPose visee;
                                NkVec3f origineStage = tete;
                                NkVec3f dirStage = vues[0].orientation * NkVec3f(0.f, 0.f, -1.f);
                                int32 source = 0; // 0 = tete, 1 = pose de visee de la main
                                if (session->LocateActionPose(hVisee, scene, fs.predictedDisplayTime, visee)) {
                                        origineStage = visee.position;
                                        dirStage = visee.orientation * NkVec3f(0.f, 0.f, -1.f);
                                        source = 1;
                                }
                                if (source != sourceVisee) {
                                        sourceVisee = source;
                                        logger.Infof("[VISEE] source : %s\n", source == 1 ? "pose de visee de la main" : "tete (repli)");
                                }
                                if (image == 60)
                                        logger.Infof("[ACTIONS] select actif : %d ; grab actif : %d\n", (int)sSelect.active, (int)sGrab.active);

                                const NkVec3f origine = origineStage + ctx.decalage;
                                inter::Rayon rayon;
                                rayon.origine = VersEquipe(origine);
                                rayon.direction = DirVersEquipe(dirStage);

                                // Teleportation par pointage.
                                inter::Vec3 cibleEquipe;
                                ctx.cibleValide = teleportation.Destination(rayon, cibleEquipe);
                                if (ctx.cibleValide) ctx.cible = DepuisEquipe(cibleEquipe);
                                if (sSelect.changed && sSelect.current && ctx.cibleValide) {
                                        ctx.decalage.x = ctx.cible.x - tete.x;
                                        ctx.decalage.z = ctx.cible.z - tete.z;
                                        logger.Infof("[TELEPORT] arrivee en x %.2f z %.2f (piece)\n", (double)ctx.cible.x,
                                                                 (double)ctx.cible.z);
                                }

                                // Saisie et pose des objets.
                                if (!objetTenu) {
                                        NkString sous;
                                        const bool objetSousRayon = saisie.ObjetSousRayon(rayon, objets, sous);
                                        if (objetSousRayon) ctx.survol = sous;
                                        else ctx.survol.Clear();
                                        if (objetSousRayon && sGrab.current) {
                                                for (const inter::ObjetInteractif &o : objets.Objets()) {
                                                        if (o.id != sous) continue;
                                                        distanceSaisie = (DepuisEquipe(o.position) - origine).Len();
                                                }
                                                const NkVec3f main = origine + dirStage * distanceSaisie;
                                                if (saisie.Saisir(sous, VersEquipe(main), objets)) {
                                                        objetTenu = true;
                                                        idTenu = sous;
                                                        logger.Infof("[SAISIE] objet attrape : %s\n", idTenu.CStr());
                                                }
                                        }
                                } else {
                                        ctx.survol.Clear();
                                        const NkVec3f main = origine + dirStage * distanceSaisie;
                                        saisie.MettreAJourMain(VersEquipe(main), objets);
                                        if (!sGrab.current) {
                                                saisie.Poser(idTenu, objets);
                                                for (const inter::ObjetInteractif &o : objets.Objets()) {
                                                        if (o.id != idTenu) continue;
                                                        const NkVec3f c = DepuisEquipe(o.position);
                                                        logger.Infof("[SAISIE] objet pose : %s en x %.2f y %.2f z %.2f (piece)\n",
                                                                                 idTenu.CStr(), (double)c.x, (double)c.y, (double)c.z);
                                                }
                                                objetTenu = false;
                                        }
                                }

                                // Panneau : lisible depuis la tete ?
                                ctx.panneauLisible = ui::EstLisibleDepuis(ctx.panneau, VersEquipe(tete + ctx.decalage));

                                // Son : position de la source dans le repere de la tete
                                // (apres la teleportation de cette image).
                                if (sonActif) {
                                        const NkVec3f oreilles = tete + ctx.decalage;
                                        const NkVec3f sourcePiece(piece::kSonX, piece::kSonY, piece::kSonZ);
                                        const NkVec3f rel = vues[0].orientation.Conjugate() * (sourcePiece - oreilles);
                                        moteurSon.SetSourcePosition(voixSon, rel.x, rel.y, rel.z);
                                        if (image % 120 == 0)
                                                logger.Infof("[SON] source dans le repere de la tete : x %.2f y %.2f z %.2f\n",
                                                                         (double)rel.x, (double)rel.y, (double)rel.z);
                                }
                        }
                }

                if (rEcran->BeginFrame()) {
                        if (auto *r2d = rEcran->GetRender2D()) {
                                // Chronometre du dessin seul : preparation des traits, sans l'attente de Present.
                                (void)chronoDessin.Reset();
                                for (uint32 oeil = 0; oeil < nkxr::NK_XR_EYE_COUNT; ++oeil) {
                                        if (vuesOk && unOeil && oeil == 1)
                                                r2d->FillRect({ panneaux[oeil].x, panneaux[oeil].y, panneaux[oeil].l, panneaux[oeil].h },
                                                                          { 0.06f, 0.07f, 0.10f, 1.f });
                                        else if (vuesOk)
                                                DessinerOeil(r2d, textePanneau, policePanneau, vues[oeil], panneaux[oeil], ctx);
                                        else
                                                r2d->FillRect({ panneaux[oeil].x, panneaux[oeil].y, panneaux[oeil].l, panneaux[oeil].h },
                                                                          { 0.2f, 0.05f, 0.05f, 1.f });
                                }
                                const NkElapsedTime dessin = chronoDessin.Elapsed();
                                if (image >= kEchauffement) gDessin.Ajouter(dessin.ToMilliseconds());
                        }
                        rEcran->Present();
                        rEcran->EndFrame();
                }

                if (xrImage) {
                        nkxr::NkXrFrameEndInfo fe;
                        fe.displayTime = fs.predictedDisplayTime;
                        session->EndFrame(fe);
                }

                const NkElapsedTime travail = chronoTravail.Elapsed();
                if (image >= kEchauffement) gTravail.Ajouter(travail.ToMilliseconds());

                ++image;
                if (imagesMax != 0 && image >= imagesMax) tourne = false;
        }

        logger.Infof("[MaChambreVR] %llu images, vues localisees : %llu\n", (unsigned long long)image,
                                 (unsigned long long)vuesLocalisees);
        Rapport(unOeil ? "periode d'image, un oeil" : "periode d'image, deux yeux", gPeriode, kBudget90HzMs);
        Rapport(unOeil ? "travail par image, un oeil" : "travail par image, deux yeux", gTravail, kBudget90HzMs);
        Rapport(unOeil ? "preparation du dessin, un oeil" : "preparation du dessin, deux yeux", gDessin, kBudget90HzMs);

        if (sonActif) moteurSon.Stop(voixSon);
        if (sonEchantillonPret) aud::AudioLoader::Free(echantillonSon);
        if (sonMoteurPret) moteurSon.Shutdown();

        nkxr::NkXrSession::Destroy(session);
        NkRenderer::Destroy(rEcran);
        NkDeviceFactory::Destroy(device);
        return vuesLocalisees > 0 ? 0 : 5;
}
