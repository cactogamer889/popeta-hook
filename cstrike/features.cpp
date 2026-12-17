#include "features.h"

// used: draw callbacks
#include "utilities/draw.h"
// used: notify
#include "utilities/notify.h"

// used: cheat variables
#include "core/variables.h"
// used: menu
#include "core/menu.h"

// used: features callbacks
#include "features/visuals.h"
#include "features/misc.h"
#include "features/legitbot.h"

// used: interfaces
#include "core/interfaces.h"
#include "sdk/interfaces/iengineclient.h"
#include "sdk/interfaces/ccsgoinput.h"
#include "sdk/interfaces/cgameentitysystem.h"
#include "sdk/datatypes/usercmd.h"
#include "sdk/interfaces/ienginecvar.h"
#include "sdk/entity.h"
#include "features/ragebot.h"
#include "features/misc/movement.h"
#include "core/convars.h"
#include "core/sdk.h"
#include "features/rage/antiaim.h"
// used: view matrix global fallback
#include "utilities/memory.h"
#include "core/patterns.h"
#include <cstring>

bool F::Setup()
{
	if (!VISUALS::Setup())
	{
		L_PRINT(LOG_ERROR) << CS_XOR("failed to setup visuals");
		return false;
	}

	return true;
}

void F::Destroy()
{
	VISUALS::OnDestroy();
}

void F::OnPresent()
{
	if (!D::bInitialized)
		return;

	D::NewFrame();
	{
		// render watermark
		MENU::RenderWatermark();

		// main window
		ImGui::PushFont(FONT::pMenu[C_GET(int, Vars.nDpiScale)]);
		// @note: here you can draw your stuff
		MENU::RenderMainWindow();
		// render notifications
		NOTIFY::Render();
		ImGui::PopFont();
	}
	D::Render();
}

// ponytail: visuals (esp, chams, thirdperson) dependem de SDK::LocalPawn/LocalController,
// que so eram setados dentro do CreateMove. Com CreateMove desligado nada aparecia.
// Atualiza aqui (main thread, todo stage) para os hooks de render terem o local sempre valido.
static void RefreshLocalPlayer()
{
	if (I::Engine == nullptr || !I::Engine->IsConnected() || !I::Engine->IsInGame())
		return;

	SDK::LocalController = CCSPlayerController::GetLocalPlayerController();
	if (SDK::LocalController == nullptr)
	{
		SDK::LocalPawn = nullptr;
		return;
	}

	const CBaseHandle hPawn = SDK::LocalController->GetPawnHandle();
	SDK::LocalPawn = hPawn.IsValid() ? I::GameResourceService->pGameEntitySystem->Get<C_CSPlayerPawn>(hPawn) : nullptr;
}

void F::OnFrameStageNotify(int nStage)
{
	RefreshLocalPlayer();
	// ponytail: hook GetMatrixForView nao dispara nesta build; a global abaixo e a mesma
	// matriz que o jogo usa no w2s (botox core/features/esp/vp_grenade.cpp:70)
	static float(*pViewMatrix)[4][4] = nullptr;
	static bool bMatrixResolved = false;
	if (!bMatrixResolved)
	{
		bMatrixResolved = true;
		pViewMatrix = reinterpret_cast<float(*)[4][4]>(MEM::ResolveRelativeAddress(MEM::FindPattern(CLIENT_DLL, PATTERNS::VIEW_MATRIX), 0x3, 0x7));
		if (pViewMatrix == nullptr)
			L_PRINT(LOG_WARNING) << "view matrix pattern not found";
	}
	if (SDK::LocalPawn != nullptr)
		SDK::CameraPosition = SDK::LocalPawn->GetEyePosition();
	if (pViewMatrix != nullptr)
		std::memcpy(&SDK::ViewMatrix, pViewMatrix, sizeof(float) * 16);

	F::VISUALS::OnFrame(nStage);
}

// movement correction angles
static QAngle_t angCorrectionView = {};

void AutomaticWeapons(CUserCmd* pCmd, CBaseUserCmdPB* pBaseCmd)
{
	// ponytail: sem pawn vivo (team-select) nao toca weapon — era freeze sem toggle nenhum
	// ponytail: vdata schema so e valido com pawn ja spawnado; sem team tambem pula
	if (SDK::LocalPawn == nullptr || SDK::LocalController == nullptr || !SDK::LocalController->IsPawnAlive() || SDK::LocalPawn->GetHealth() <= 0)
		return;
	C_CSWeaponBaseGun* current_weapon = SDK::LocalPawn->GetCurrentWeapon();
	if (current_weapon == nullptr)
		return;

	// ponytail: transicao 1x por arma — se crashar apos weapon ok sem vdata ok, VData offset e o culprit
	{ static void* s_prev{}; if ((void*)current_weapon != s_prev) { L_PRINT(LOG_INFO) << "AutoWep weapon " << (void*)current_weapon; s_prev = (void*)current_weapon; } }
	CCSWeaponBaseVData* vdata = current_weapon->GetWeaponVData();
	{ static bool s_v{}; if (!s_v) { s_v = true; L_PRINT(LOG_INFO) << "AutoWep vdata_done v=" << (void*)vdata; } }
	if (vdata == nullptr)
		return;

	if (vdata->IsFullAuto())
		return;

	int wepType = vdata->GetWeaponType();
	if (wepType == WEAPONTYPE_GRENADE || wepType == WEAPONTYPE_C4 || wepType == WEAPONTYPE_STACKABLEITEM)
		return;

	if (!SDK::LocalPawn->CanAttack())
	{
		pCmd->nButtons.nValue &= ~(IN_ATTACK | IN_SECOND_ATTACK);
		pCmd->nButtons.nValueChanged &= ~(IN_ATTACK | IN_SECOND_ATTACK);
		pCmd->nButtons.nValueScroll &= ~(IN_ATTACK | IN_SECOND_ATTACK);
	}
	else
	{
		pCmd->csgoUserCmd.nAttack1StartHistoryIndex = 0;
	}
}

void F::OnCreateMove(CUserCmd* pCmd, CBaseUserCmdPB* pBaseCmd, CCSPlayerController* pLocalController)
{
	// ponytail: granular bisect 1x — tag antes de cada etapa; ultima tag = crasha
	#define FSTEP(n) static bool s_##n{}; if(!s_##n){s_##n=true;L_PRINT(LOG_INFO) << "F::OnCreateMove: " #n;}
	// ponytail: bisect m05765 (user) — so MISC dentro do CreateMove (bhop/jump etc); resto desligado ate achar o crash
	FSTEP(misc_start)
	F::MISC::OnMove(pCmd, pBaseCmd, pLocalController, SDK::LocalPawn);
	FSTEP(misc_done)
	return;
#if 0
	FSTEP(legit_start)
	F::LEGITBOT::OnMove(pCmd, pBaseCmd, pLocalController, SDK::LocalPawn);
	FSTEP(legit_done) FSTEP(rage_start)
	F::RAGEBOT::OnMove(pCmd, pBaseCmd, pLocalController, SDK::LocalPawn);
	FSTEP(rage_done) FSTEP(autoweapon_start)
	AutomaticWeapons(pCmd, pBaseCmd);
	FSTEP(autoweapon_done) FSTEP(correctmove_start)

	if (const int32_t nMoveType = SDK::LocalPawn->GetMoveType(); nMoveType != MOVETYPE_NOCLIP && nMoveType != MOVETYPE_LADDER && SDK::LocalPawn->GetWaterLevel() < WL_WAIST)
		F::RAGEBOT::ANTIAIM::CorrectMovement(pCmd, pBaseCmd, I::Input->vecViewAngle);
	FSTEP(correctmove_done) FSTEP(quantized_start)
	if (CONVAR::sv_quantize_movement_input->value.i1)
		F::MISC::MOVEMENT::AdjustAnglesForQuantizedMovement(pCmd, pBaseCmd, SDK::LocalPawn, !C_GET(bool, Vars.bAntiUntrusted));
	FSTEP(quantized_done) FSTEP(histloop_start)

	// loop through all tick commands
	if (pCmd->csgoUserCmd.inputHistoryField.pRep == nullptr)
		return;
	for (int nSubTick = 0; nSubTick < pCmd->csgoUserCmd.inputHistoryField.pRep->nAllocatedSize; nSubTick++)
	{
		CCSGOInputHistoryEntryPB* pInputEntry = pCmd->GetInputHistoryEntry(nSubTick);
		if (pInputEntry == nullptr || pInputEntry->pViewAngles == nullptr)
			continue;

		// save view angles for movement correction
		angCorrectionView = pInputEntry->pViewAngles->angValue;

		// movement correction & anti-untrusted
		F::MISC::MOVEMENT::ValidateUserCommand(pCmd, pBaseCmd, pInputEntry, angCorrectionView);
	}
#endif
}

bool F::OnDrawObject(void* pAnimatableSceneObjectDesc, void* pDx11, CMeshData* arrMeshDraw, int nDataCount, void* pSceneView, void* pSceneLayer, void* pUnk, void* pUnk2)
{
	return VISUALS::OnDrawObject(pAnimatableSceneObjectDesc, pDx11, arrMeshDraw, nDataCount, pSceneView, pSceneLayer, pUnk, pUnk2);
}
