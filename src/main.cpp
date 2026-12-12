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

#include "NKXR/NKXR.h"

#include "piece/Piece.h"

using namespace nkentseu;
using namespace nkentseu::renderer;
namespace nkxr = nkentseu::xr;

static void ConfigureAppData(NkAppData &d) { d.appName = "MaChambreVR"; }
NK_REGISTER_ENTRY_APPDATA_UPDATER(ConfigureAppData)

namespace {

	struct Panneau {
		float32 x, y, l, h;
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
		logger.Infof("[MESURE] %s : %u images ; mediane %.2f ms ; p99 %.2f ms ; max %.2f ms ; au-dessus de %.1f ms : %u\n",
					 nom, (unsigned)m.n, (double)m.ms[m.n / 2], (double)m.ms[(m.n * 99) / 100],
					 (double)m.ms[m.n - 1], (double)budgetMs, (unsigned)depasse);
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

	void Segment(NkRender2D *r2d, const nkxr::NkXrView &vue, const Panneau &p, const NkVec3f &a, const NkVec3f &b,
				 const NkVec4f &couleur) {
		NkVec3f la = VersOeil(vue, a), lb = VersOeil(vue, b);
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

	void Quad(NkRender2D *r2d, const nkxr::NkXrView &vue, const Panneau &p, const NkVec3f &a, const NkVec3f &b,
			  const NkVec3f &c, const NkVec3f &d, const NkVec4f &couleur) {
		Segment(r2d, vue, p, a, b, couleur);
		Segment(r2d, vue, p, b, c, couleur);
		Segment(r2d, vue, p, c, d, couleur);
		Segment(r2d, vue, p, d, a, couleur);
	}

	void DessinerOeil(NkRender2D *r2d, const nkxr::NkXrView &vue, const Panneau &p) {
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

		r2d->DrawRect({ p.x, p.y, p.l, p.h }, { 0.5f, 0.5f, 0.55f, 1.f }, 1.f);
	}

	uint64 LireImages(const NkEntryState &state) {
		for (usize i = 0; i + 1 < state.args.Size(); ++i) {
			uint64 n = 0;
			if (state.args[i] == "--images" && state.args[i + 1].ToUInt64(n)) return n;
		}
		return 0;
	}

} 

int nkmain(const NkEntryState &state) {
	const uint64 imagesMax = LireImages(state);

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
	logger.Infof("[MaChambreVR] API graphique : %s ; systeme XR : %s ; vsync : %s\n", NkGraphicsApiName(devInit.api),
				 session->GetSystemInfo().systemName, kVsync ? "oui" : "non");

	const float32 demi = (float32)devInit.width * 0.5f;
	const Panneau panneaux[nkxr::NK_XR_EYE_COUNT] = { { 0.f, 0.f, demi, (float32)devInit.height },
			                                  { demi, 0.f, demi, (float32)devInit.height } };
	nkxr::NkXrView vues[nkxr::NK_XR_EYE_COUNT];
	uint64 image = 0, vuesLocalisees = 0;
	NkChrono chronoPeriode;  
	NkChrono chronoTravail; 
	bool tourne = true;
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
			if (vuesOk) ++vuesLocalisees;
		}

		if (rEcran->BeginFrame()) {
			if (auto *r2d = rEcran->GetRender2D()) {
				for (uint32 oeil = 0; oeil < nkxr::NK_XR_EYE_COUNT; ++oeil) {
					if (vuesOk)
						DessinerOeil(r2d, vues[oeil], panneaux[oeil]);
					else
						r2d->FillRect({ panneaux[oeil].x, panneaux[oeil].y, panneaux[oeil].l, panneaux[oeil].h },
									  { 0.2f, 0.05f, 0.05f, 1.f });
				}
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
	Rapport("periode d'image", gPeriode, kBudget90HzMs);
	Rapport("travail par image", gTravail, kBudget90HzMs);
	nkxr::NkXrSession::Destroy(session);
	NkRenderer::Destroy(rEcran);
	NkDeviceFactory::Destroy(device);
	return vuesLocalisees > 0 ? 0 : 5;
}