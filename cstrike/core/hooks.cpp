#include "hooks.h"
#include "patterns.h"

// used: variables
#include "variables.h"

// used: game's sdk
#include "../sdk/interfaces/iswapchaindx11.h"
#include "../sdk/interfaces/iviewrender.h"
#include "../sdk/interfaces/cgameentitysystem.h"
#include "../sdk/interfaces/ccsgoinput.h"
#include "../sdk/interfaces/iinputsystem.h"
#include "../sdk/interfaces/iengineclient.h"
#include "../sdk/interfaces/inetworkclientservice.h"
#include "../sdk/interfaces/iglobalvars.h"
#include "../sdk/interfaces/imaterialsystem.h"
#include "../sdk/interfaces/ipvs.h"

// used: viewsetup
#include "../sdk/datatypes/viewsetup.h"

// used: entity
#include "../sdk/entity.h"

// used: get virtual function, find pattern, ...
#include "../utilities/memory.h"
// used: inputsystem
#include "../utilities/inputsystem.h"
// used: draw
#include "../utilities/draw.h"

// used: features callbacks
#include "../features.h"
// used: CRC rebuild
#include "../features/CRC.h"

// used: game's interfaces
#include "interfaces.h"
#include "sdk.h"

// used: menu
#include "menu.h"
#include "../features/prediction/engine.h"
#include <deque>

bool H::Setup()
{
	if (MH_Initialize() != MH_OK)
	{
		L_PRINT(LOG_ERROR) << CS_XOR("failed to initialize minhook");

		return false;
	}
	L_PRINT(LOG_INFO) << CS_XOR("minhook initialization completed");

	// DirectX & Window Hook (blegacyatt-style: dummy swapchain vtable addresses)
	if (I::PresentAddress != nullptr)
	{
		if (!hkPresent.Create(I::PresentAddress, reinterpret_cast<void*>(&Present)))
			return false;
		L_PRINT(LOG_INFO) << CS_XOR("Present hook has been created");
	}
	else
		L_PRINT(LOG_WARNING) << CS_XOR("Present address unavailable, skipping d3d hooks");

	if (I::ResizeBuffersAddress != nullptr)
	{
		if (!hkResizeBuffers.Create(I::ResizeBuffersAddress, reinterpret_cast<void*>(&ResizeBuffers)))
			return false;
		L_PRINT(LOG_INFO) << CS_XOR("ResizeBuffers hook has been created");
	}

	if (I::CreateSwapChainAddress != nullptr)
	{
		if (!hkCreateSwapChain.Create(I::CreateSwapChainAddress, reinterpret_cast<void*>(&CreateSwapChain)))
			return false;
		L_PRINT(LOG_INFO) << CS_XOR("CreateSwapChain hook has been created");
	}

	// [GROUP 1]
	// @ida: class CViewRender->OnRenderStart call GetMatricesForView
   if (!hkGetMatrixForView.Create(MEM::FindPattern(CLIENT_DLL, PATTERNS::GET_MATRIX_FOR_VIEW), reinterpret_cast<void*>(&GetMatrixForView)))
   return false;
   L_PRINT(LOG_INFO) << CS_XOR("\"GetMatrixForView\" hook has been created");

	// @ida: #STR: cl: CreateMove clamped invalid attack history index %d in frame history to -1. Was %d, frame history size %d.\n
   if (!hkCreateMove.Create(MEM::FindPattern(CLIENT_DLL, PATTERNS::CREATE_MOVE), reinterpret_cast<void*>(&CreateMove)))
    return false;
   L_PRINT(LOG_INFO) << CS_XOR("\"CreateMove\" hook has been created");

   if (!hkMouseInputEnabled.Create(MEM::GetVFunc(I::Input, VTABLE::CLIENT::MOUSEINPUTENABLED), reinterpret_cast<void*>(&MouseInputEnabled)))
   return false;
   L_PRINT(LOG_INFO) << CS_XOR("\"MouseInputEnabled\" hook has been created");


	if (!hkFrameStageNotify.Create(MEM::FindPattern(CLIENT_DLL, PATTERNS::FRAME_STAGE_NOTIFY), reinterpret_cast<void*>(&FrameStageNotify)))
		return false;
	L_PRINT(LOG_INFO) << CS_XOR("\"FrameStageNotify\" hook has been created");
	// [GROUP 1]
	// [GROUP 1]
	// in ida it will go in order as
	// @ida: #STR: ; "game_newmap"
	// @ida: #STR: ; "mapname"
	// @ida: #STR: ; "transition"
	// and the pattern is in the first one "game_newmap"
   if (!hkLevelInit.Create(MEM::FindPattern(CLIENT_DLL, PATTERNS::LEVEL_INIT), reinterpret_cast<void*>(&LevelInit)))
   return false;
L_PRINT(LOG_INFO) << CS_XOR("\"LevelInit\" hook has been created");


	// @ida: ClientModeShared -> #STR: "map_shutdown"
   if (!hkLevelShutdown.Create(MEM::FindPattern(CLIENT_DLL, PATTERNS::LEVEL_SHUTDOWN), reinterpret_cast<void*>(&LevelShutdown)))
   return false;
   L_PRINT(LOG_INFO) << CS_XOR("\"LevelShutdown\" hook has been created");


	// @note: seems to do nothing for now...
	// @ida: ClientModeCSNormal->OverrideView idx 15
	//v21 = flSomeWidthSize * 0.5;
	//v22 = *flSomeHeightSize * 0.5;
	//*(float*)(pSetup + 0x49C) = v21; // m_OrthoRight
	//*(float*)(pSetup + 0x494) = -v21; // m_OrthoLeft
	//*(float*)(pSetup + 0x498) = -v22; // m_OrthoTop
	//*(float*)(pSetup + 0x4A0) = v22; // m_OrthoBottom
   if (!hkOverrideView.Create(MEM::FindPattern(CLIENT_DLL, PATTERNS::OVERRIDE_VIEW), reinterpret_cast<void*>(&OverrideView)))
   return false;
   L_PRINT(LOG_INFO) << CS_XOR("\"OverrideView\" hook has been created");


   if (!hkValidateInput.Create(MEM::FindPattern(CLIENT_DLL, PATTERNS::VALIDATE_INPUT), reinterpret_cast<void*>(&ValidateInput)))
   return false;
   L_PRINT(LOG_INFO) << CS_XOR("\"ValidateInput\" hook has been created");


	// [GROUP 2]
	// Credit: https://www.unknowncheats.me/forum/4253223-post6185.html
	if (!hkDrawObject.Create(MEM::FindPattern(SCENESYSTEM_DLL, PATTERNS::DRAW_OBJECT), reinterpret_cast<void*>(&DrawObject)))
		return false;
	L_PRINT(LOG_INFO) << CS_XOR("\"DrawObject\" hook has been created");

	if (!hkIsRelativeMouseMode.Create(MEM::FindPattern(INPUTSYSTEM_DLL, PATTERNS::RELATIVE_MOUSE_MODE), reinterpret_cast<void*>(&IsRelativeMouseMode)))
		return false;
	L_PRINT(LOG_INFO) << CS_XOR("\"IsRelativeMouseMode\" hook has been created");

	if (!hkRenderBatchList.Create(MEM::FindPattern(SCENESYSTEM_DLL, PATTERNS::RENDER_BATCH_LIST), reinterpret_cast<void*>(&RenderBatchList)))
		return false;
	L_PRINT(LOG_INFO) << CS_XOR("\"RenderBatchList\" hook has been created");

	// [GROUP 3]
	if (!hkDrawScopeOverlay.Create(MEM::GetAbsoluteAddress(MEM::FindPattern(CLIENT_DLL, PATTERNS::DRAW_SCOPE_OVERLAY_CALL), 0x1), reinterpret_cast<void*>(&DrawScopeOverlay)))
		return false;
	L_PRINT(LOG_INFO) << CS_XOR("\"DrawScopeOverlay\" hook has been created");
	if (!hkGetFOV.Create(MEM::GetAbsoluteAddress(MEM::FindPattern(CLIENT_DLL, PATTERNS::GET_FOV_CALL), 0x1), reinterpret_cast<void*>(&GetFOV)))
		return false;
	L_PRINT(LOG_INFO) << CS_XOR("\"GetFOV\" hook has been created");
	if (!hkOnAddEntity.Create(MEM::FindPattern(CLIENT_DLL, PATTERNS::ON_ADD_ENTITY), reinterpret_cast<void*>(&OnAddEntity)))
		return false;
	L_PRINT(LOG_INFO) << CS_XOR("\"OnAddEntity\" hook has been created");
	if (!hkOnRemoveEntity.Create(MEM::FindPattern(CLIENT_DLL, PATTERNS::ON_REMOVE_ENTITY), reinterpret_cast<void*>(&OnRemoveEntity)))
		return false;
	L_PRINT(LOG_INFO) << CS_XOR("\"OnRemoveEntity\" hook has been created");

	return true;
}

void H::Destroy()
{
	MH_DisableHook(MH_ALL_HOOKS);
	MH_RemoveHook(MH_ALL_HOOKS);

	MH_Uninitialize();
}

HRESULT __stdcall H::Present(IDXGISwapChain* pSwapChain, UINT uSyncInterval, UINT uFlags)
{
	const auto oPresent = hkPresent.GetOriginal();
	I::DxgiSwapChain = pSwapChain;

	if (I::RenderTargetView == nullptr)
	{
		L_PRINT(LOG_INFO) << CS_XOR("Target view is nullptr. Recreating...");
		I::CreateRenderTarget();
	}

	if (I::RenderTargetView != nullptr && I::DeviceContext != nullptr)
		I::DeviceContext->OMSetRenderTargets(1, &I::RenderTargetView, nullptr);

	F::OnPresent();

	return oPresent(pSwapChain, uSyncInterval, uFlags);
}

HRESULT CS_FASTCALL H::ResizeBuffers(IDXGISwapChain* pSwapChain, std::uint32_t nBufferCount, std::uint32_t nWidth, std::uint32_t nHeight, DXGI_FORMAT newFormat, std::uint32_t nFlags)
{
	const auto oResizeBuffer = hkResizeBuffers.GetOriginal();
	I::DestroyRenderTarget();

	auto hResult = oResizeBuffer(pSwapChain, nBufferCount, nWidth, nHeight, newFormat, nFlags);
	if (SUCCEEDED(hResult))
	{
		L_PRINT(LOG_INFO) << CS_XOR("Recreating target view after resizing");
		I::DxgiSwapChain = pSwapChain;
		I::CreateRenderTarget();
	}

	return hResult;
}

HRESULT __stdcall H::CreateSwapChain(IDXGIFactory* pFactory, IUnknown* pDevice, DXGI_SWAP_CHAIN_DESC* pDesc, IDXGISwapChain** ppSwapChain)
{
	const auto oCreateSwapChain = hkCreateSwapChain.GetOriginal();

	I::DestroyRenderTarget();
	L_PRINT(LOG_INFO) << CS_XOR("render target view has been destroyed");

	return oCreateSwapChain(pFactory, pDevice, pDesc, ppSwapChain);
}

long H::WndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	if (D::OnWndProc(hWnd, uMsg, wParam, lParam))
		return 1L;

	return ::CallWindowProcW(IPT::pOldWndProc, hWnd, uMsg, wParam, lParam);
}

ViewMatrix_t* CS_FASTCALL H::GetMatrixForView(CRenderGameSystem* pRenderGameSystem, IViewRender* pViewRender, ViewMatrix_t* pOutWorldToView, ViewMatrix_t* pOutViewToProjection, ViewMatrix_t* pOutWorldToProjection, ViewMatrix_t* pOutWorldToPixels)
{
	const auto oGetMatrixForView = hkGetMatrixForView.GetOriginal();
	if (oGetMatrixForView == nullptr)
		return nullptr;
	ViewMatrix_t* matResult = oGetMatrixForView(pRenderGameSystem, pViewRender, pOutWorldToView, pOutViewToProjection, pOutWorldToProjection, pOutWorldToPixels);

	// get view matrix
	if (pOutWorldToProjection != nullptr)
		SDK::ViewMatrix = *pOutWorldToProjection;
	// get camera position
	// @note: ida @GetMatrixForView(global_pointer, pRenderGameSystem + 16, ...)
	if (pViewRender != nullptr)
		SDK::CameraPosition = pViewRender->vecOrigin;

	return matResult;
}

void DebugInputHistory(CCSGOInputHistoryEntryPB* pInputEntry)
{
	if (pInputEntry == nullptr)
		return;
	CMsgQAngle* view = pInputEntry->pViewAngles;
	if (view)
		L_PRINT(LOG_INFO) << "pViewAngles: " << view->angValue;

	CMsgVector* shootpos = pInputEntry->pShootPosition;
	if (shootpos)
		L_PRINT(LOG_INFO) << "pShootPosition: " << shootpos->vecValue;

	CMsgVector* headpos = pInputEntry->pTargetHeadPositionCheck;
	if (headpos)
		L_PRINT(LOG_INFO) << "pTargetHeadPositionCheck: " << headpos->vecValue;

	CMsgVector* targetpos = pInputEntry->pTargetAbsPositionCheck;
	if (targetpos)
		L_PRINT(LOG_INFO) << "pTargetAbsPositionCheck: " << targetpos->vecValue;

	CMsgQAngle* targetang = pInputEntry->pTargetAngPositionCheck;
	if (targetang)
		L_PRINT(LOG_INFO) << "pTargetAngPositionCheck: " << targetang->angValue;

	CCSGOInterpolationInfoPB_CL* cl_interp = pInputEntry->cl_interp;
	if (cl_interp)
	{
		L_PRINT(LOG_INFO) << "cl_interp:";
		L_PRINT(LOG_INFO) << "flFraction = " << cl_interp->flFraction;
	}
	CCSGOInterpolationInfoPB* sv_interp0 = pInputEntry->sv_interp0;
	if (sv_interp0)
	{
		L_PRINT(LOG_INFO) << "sv_interp0:";
		L_PRINT(LOG_INFO) << "flFraction = " << sv_interp0->flFraction;
		L_PRINT(LOG_INFO) << "nSrcTick = " << sv_interp0->nSrcTick;
		L_PRINT(LOG_INFO) << "nDstTick = " << sv_interp0->nDstTick;
	}
	CCSGOInterpolationInfoPB* sv_interp1 = pInputEntry->sv_interp1;
	if (sv_interp1)
	{
		L_PRINT(LOG_INFO) << "sv_interp1:";
		L_PRINT(LOG_INFO) << "flFraction = " << sv_interp1->flFraction;
		L_PRINT(LOG_INFO) << "nSrcTick = " << sv_interp1->nSrcTick;
		L_PRINT(LOG_INFO) << "nDstTick = " << sv_interp1->nDstTick;
	}
	CCSGOInterpolationInfoPB* player_interp = pInputEntry->player_interp;
	if (player_interp)
	{
		L_PRINT(LOG_INFO) << "player_interp:";
		L_PRINT(LOG_INFO) << "flFraction = " << player_interp->flFraction;
		L_PRINT(LOG_INFO) << "nSrcTick = " << player_interp->nSrcTick;
		L_PRINT(LOG_INFO) << "nDstTick = " << player_interp->nDstTick;
	}

	double flTick = static_cast<double>(pInputEntry->nPlayerTickCount) + static_cast<double>(pInputEntry->flPlayerTickFraction);
	L_PRINT(LOG_INFO) << "flTick = " << flTick;

	L_PRINT(LOG_INFO) << "nTargetEntIndex = " << pInputEntry->nTargetEntIndex;
}



static void double_tap()
{
	// ponytail: granular bisect 1x — tag antes de cada deref; ultima tag = crasha
	#define DTSTEP(n) static bool s_dt_##n{}; if(!s_dt_##n){s_dt_##n=true;L_PRINT(LOG_INFO) << "double_tap: " #n;}
	DTSTEP(enter)
	if (!C_GET(bool, Vars.bRageEnable) || !C_GET(bool, Vars.bDoubletap))
		return;
	DTSTEP(gate_ok)
	C_CSWeaponBaseGun* active_weapon = SDK::LocalPawn->GetCurrentWeapon();
	DTSTEP(weapon_done)
	L_PRINT(LOG_INFO) << "double_tap: weapon=" << reinterpret_cast<std::uintptr_t>(active_weapon);
	if (active_weapon == nullptr)
		return;
	CUserCmd* cmd = SDK::Cmd;
	static int shot_count{};
	float offset_tick{};
	DTSTEP(schema_start)
	float temp = active_weapon->GetNextPrimaryAttackTickRatio() + modff(active_weapon->GetWatOffset(), &offset_tick);
	DTSTEP(schema_done)
	int next_attack = active_weapon->GetNextPrimaryAttackTick();
	float shoot_tick = next_attack + offset_tick;
	if (temp >= 1)
		++shoot_tick;
	if (temp < 0)
		--shoot_tick;

	bool f = shot_count % 2;

	if (cmd->csgoUserCmd.nAttack1StartHistoryIndex > -1)
		shot_count++;

	if (cmd->csgoUserCmd.inputHistoryField.pRep == nullptr)
		return;
	for (int i = 0; i < cmd->csgoUserCmd.inputHistoryField.nCurrentSize; i++)
	{
		auto input_history = cmd->GetInputHistoryEntry(i);
		if (input_history == nullptr)
			continue;

		input_history->nPlayerTickCount = f ? shoot_tick - 1 : 0;
		input_history->flPlayerTickFraction = 0.f;
	}
	cmd->csgoUserCmd.nAttack1StartHistoryIndex = -1;
}

std::deque<C_SmokeGrenadeProjectile*> smokeProjectiles{};

void HandleRemovals(C_CSPlayerPawn* pLocalPawn)
{
	for (C_SmokeGrenadeProjectile* smoke : smokeProjectiles)
	{
		if (C_GET(RemovalsDropdown_t, Vars.nRemovals) & ERemovalsDropdown::REMOVALS_SMOKE)
		{
			smoke->DidSmokeEffect() = true;
			smoke->GetSmokeDetonationPos() = Vector_t{};
			continue;
		}

		if (C_GET(bool, Vars.bWorldModulation))
		{
			Color_t smokeColor = C_GET(ColorPickerVar_t, Vars.colParticles).colValue;
			smoke->GetSmokeColor() = Vector_t(smokeColor.r, smokeColor.g, smokeColor.b);
		}
	}

	if (C_GET(unsigned int, Vars.nRemovals) & REMOVALS_FLASH)
		pLocalPawn->GetFlashMaxAlpha() = 0.0f;
	else
		pLocalPawn->GetFlashMaxAlpha() = 255.0f;
}

//bool CS_FASTCALL H::CreateMove(CCSGOInput* pInput, int nSlot, CUserCmd* pCmd)
bool CS_FASTCALL H::CreateMove(CCSGOInput* pInput, int nSlot, float flInputSampleTime, bool bActive)
{
	const auto oCreateMove = hkCreateMove.GetOriginal();
	if (oCreateMove == nullptr || pInput == nullptr)
		return true;
	const bool bResult = oCreateMove(pInput, nSlot, flInputSampleTime, bActive);
	if (!bActive)
		return bResult;
	static bool s_bLogGate = false, s_bLogCmd = false, s_bLogBase = false, s_bLogCtrl = false, s_bLogPawn = false;
	if (I::Engine == nullptr || !I::Engine->IsConnected() || !I::Engine->IsInGame())
	{
		if (!s_bLogGate) { s_bLogGate = true; L_PRINT(LOG_INFO) << "CreateMove gate: engine null/not connected/not in game"; }
		return bResult;
	}

	CUserCmd* pCmd = pInput->GetUserCmd();
	SDK::Cmd = pCmd;
	I::Input = pInput;
	if (SDK::Cmd == nullptr)
	{
		if (!s_bLogCmd) { s_bLogCmd = true; L_PRINT(LOG_INFO) << "CreateMove gate: GetUserCmd nullptr"; }
		return bResult;
	}

	CBaseUserCmdPB* pBaseCmd = SDK::Cmd->csgoUserCmd.pBaseCmd;
	if (pBaseCmd == nullptr)
	{
		if (!s_bLogBase) { s_bLogBase = true; L_PRINT(LOG_INFO) << "CreateMove gate: pBaseCmd nullptr"; }
		return bResult;
	}

	SDK::LocalController = CCSPlayerController::GetLocalPlayerController();
	if (SDK::LocalController == nullptr)
	{
		if (!s_bLogCtrl) { s_bLogCtrl = true; L_PRINT(LOG_INFO) << "CreateMove gate: LocalController nullptr"; }
		return bResult;
	}

	// ponytail: crash in-game, lobby OK. Bissect: logue 1x antes de cada etapa; ultima linha = crasha.
	static bool s_bLogR0=false,s_bLogR1=false,s_bLogB0=false,s_bLogB1=false,s_bLogM0=false,s_bLogM1=false,s_bLogE0=false,s_bLogE1=false,s_bLogD0=false; if(!s_bLogR0){s_bLogR0=true;L_PRINT(LOG_INFO)<<"CreateMove stage: removals start";}
	// ponytail: team-select = controller sem pawn handle valido; Get<>() com handle invalido lia lixo.
	// So busca pawn quando handle valido; caso contrario aborta sem tocar features (1x log = bissect).
	{ static bool s_bLogHandle{}; const auto hPawn = SDK::LocalController->GetPawnHandle();
	  if (!hPawn.IsValid())
	  {
	    if (!s_bLogHandle) { s_bLogHandle = true; L_PRINT(LOG_INFO) << "CreateMove gate: pawn handle invalid (team-select) ctrl=" << reinterpret_cast<std::uintptr_t>(SDK::LocalController); }
	    SDK::LocalPawn = nullptr;
	    return bResult;
	  }
	}
	SDK::LocalPawn = I::GameResourceService->pGameEntitySystem->Get<C_CSPlayerPawn>(SDK::LocalController->GetPawnHandle());
	if (SDK::LocalPawn == nullptr)
	{
		if (!s_bLogPawn) { s_bLogPawn = true; L_PRINT(LOG_INFO) << "CreateMove gate: LocalPawn nullptr (GetPawnHandle)"; }
		return bResult;
	}

	if (!s_bLogR0) { s_bLogR0 = true; L_PRINT(LOG_INFO) << "CreateMove stage: removals start"; }
	HandleRemovals(SDK::LocalPawn);
	if (!s_bLogR1) { s_bLogR1 = true; L_PRINT(LOG_INFO) << "CreateMove stage: removals done"; }
	if (!s_bLogB0) { s_bLogB0 = true; L_PRINT(LOG_INFO) << "CreateMove stage: Begin start"; }
	// ponytail: Prediction Begin/End precisam pawn valido; sem pawn (team select) Begin lia null.
	g_PredictionSystem->Begin(pInput, pCmd);
	if (!s_bLogB1) { s_bLogB1 = true; L_PRINT(LOG_INFO) << "CreateMove stage: Begin done"; }
	if (!s_bLogM0) { s_bLogM0 = true; L_PRINT(LOG_INFO) << "CreateMove stage: OnCreateMove start"; }
	F::OnCreateMove(SDK::Cmd, pBaseCmd, SDK::LocalController);
	if (!s_bLogM1) { s_bLogM1 = true; L_PRINT(LOG_INFO) << "CreateMove stage: OnCreateMove done"; }
	if (!s_bLogE0) { s_bLogE0 = true; L_PRINT(LOG_INFO) << "CreateMove stage: End start"; }
	g_PredictionSystem->End(pInput, pCmd);
	if (!s_bLogE1) { s_bLogE1 = true; L_PRINT(LOG_INFO) << "CreateMove stage: End done"; }
	if (!s_bLogD0) { s_bLogD0 = true; L_PRINT(LOG_INFO) << "CreateMove ok: full pipeline"; }

	// TODO : We need to fix CRC saving
	// 
	// There seems to be an issue within CBasePB and the classes that derive it.
	// So far, you may be unable to press specific keys such as crouch and automatic shooting.
	// A dodgy fix would be to comment it out but it still doesn't fix the bhop etc.

	//CRC::Save(pBaseCmd);
	//if (CRC::CalculateCRC(pBaseCmd) == true)
	//	CRC::Apply(SDK::Cmd);

	// ponytail: heartbeat — prova frames continuos apos arma valida
	{ static int s_hb{}; if (++s_hb % 500 == 0) L_PRINT(LOG_INFO) << "CreateMove heartbeat n=" << s_hb; }
	double_tap();
	{ static bool s_dtDone{}; if (!s_dtDone) { s_dtDone = true; L_PRINT(LOG_INFO) << "CreateMove stage: double_tap done"; } }
	return bResult;
}

bool CS_FASTCALL H::MouseInputEnabled(void* pThisptr)
{
	// ponytail: bisect 1x — se nunca imprimir, vtable23 nao dispara nesta build
	{ static bool s_m{}; if (!s_m) { s_m = true; L_PRINT(LOG_INFO) << "MouseInputEnabled hook FIRED opened=" << MENU::bMainWindowOpened; } }
	const auto oMouseInputEnabled = hkMouseInputEnabled.GetOriginal();
	if (oMouseInputEnabled == nullptr)
		return false;
	return MENU::bMainWindowOpened ? false : oMouseInputEnabled(pThisptr);
}

void CS_FASTCALL H::FrameStageNotify(void* rcx, int nFrameStage)
{
	const auto oFrameStageNotify = hkFrameStageNotify.GetOriginal();
	F::OnFrameStageNotify(nFrameStage);

	return oFrameStageNotify(rcx, nFrameStage);
}

__int64* CS_FASTCALL H::LevelInit(void* pClientModeShared, const char* szNewMap)
{
	const auto oLevelInit = hkLevelInit.GetOriginal();
	// if global variables are not captured during I::Setup or we join a new game, recapture it
	if (I::GlobalVars == nullptr)
		if (auto p = MEM::FindPattern(CLIENT_DLL, PATTERNS::GLOBAL_VARS))
			I::GlobalVars = *reinterpret_cast<IGlobalVars**>(MEM::GetAbsoluteAddress(p, 0x3));
	
	// disable model occlusion
	I::PVS->Set(false);

	return oLevelInit(pClientModeShared, szNewMap);
}

__int64 CS_FASTCALL H::LevelShutdown(void* pClientModeShared)
{
	const auto oLevelShutdown = hkLevelShutdown.GetOriginal();
	// reset global variables since it got discarded by the game
	I::GlobalVars = nullptr;
	// ponytail: sem isto ponteiros cacheados do mapa anterior ficam stale na transicao
	// team-select (LocalPawn/LocalController apontando p/ entidade morta = AV no 1o CreateMove novo)
	SDK::LocalPawn = nullptr;
	SDK::LocalController = nullptr;
	SDK::Cmd = nullptr;

	return oLevelShutdown(pClientModeShared);
}

void CS_FASTCALL H::DrawObject(void* pAnimatableSceneObjectDesc, void* pDx11, CMeshData* arrMeshDraw, int nDataCount, void* pSceneView, void* pSceneLayer, void* pUnk, void* pUnk2)
{
	const auto oDrawObject = hkDrawObject.GetOriginal();
	if (!I::Engine->IsConnected() || !I::Engine->IsInGame())
		return oDrawObject(pAnimatableSceneObjectDesc, pDx11, arrMeshDraw, nDataCount, pSceneView, pSceneLayer, pUnk, pUnk2);

	if (SDK::LocalController == nullptr || SDK::LocalPawn == nullptr)
		return oDrawObject(pAnimatableSceneObjectDesc, pDx11, arrMeshDraw, nDataCount, pSceneView, pSceneLayer, pUnk, pUnk2);

	if (!F::OnDrawObject(pAnimatableSceneObjectDesc, pDx11, arrMeshDraw, nDataCount, pSceneView, pSceneLayer, pUnk, pUnk2))
		oDrawObject(pAnimatableSceneObjectDesc, pDx11, arrMeshDraw, nDataCount, pSceneView, pSceneLayer, pUnk, pUnk2);
}

void* CS_FASTCALL H::IsRelativeMouseMode(void* pThisptr, bool bActive)
{
	// ponytail: bisect 1x
	{ static bool s_r1{}; if (!s_r1) { s_r1 = true; L_PRINT(LOG_INFO) << "IsRelative start active=" << bActive << " opened=" << MENU::bMainWindowOpened; } }
	const auto oIsRelativeMouseMode = hkIsRelativeMouseMode.GetOriginal();
	if (oIsRelativeMouseMode == nullptr)
		return nullptr;

	MENU::bMainActive = bActive;
	{ static bool s_r{}; if (!s_r) { s_r = true; L_PRINT(LOG_INFO) << "IsRelativeMouseMode hook FIRED active=" << bActive << " opened=" << MENU::bMainWindowOpened; } }

	if (MENU::bMainWindowOpened)
		return oIsRelativeMouseMode(pThisptr, false);

	return oIsRelativeMouseMode(pThisptr, bActive);
}

// ponytail: botox guards everything with SEH + pointer sanity (world/scene.cpp tint_records/tint_primitives).
// Sem isso, um desc/material nulo no fim do mapa derruba o jogo com world modulation ligado.
static void ModulateBatchList(void* a1)
{
	__try
	{
		void** SceneObjectDesc = *reinterpret_cast<void***>(reinterpret_cast<uintptr_t>(a1) + 0x38);
		if (SceneObjectDesc == nullptr)
			return;

		const char* something = reinterpret_cast<const char*(__fastcall*)(void*)>(*reinterpret_cast<void***>(SceneObjectDesc)[0])(SceneObjectDesc);
		if (something == nullptr)
			return;
		auto classname = std::string_view(something);
		auto v10 = *reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(a1) + 0x18);
		if (v10 == nullptr)
			return;

		class CAggregateSceneObjectData
		{
		public:
			MEM_PAD(0x38);
			Color_t m_rgba;
			MEM_PAD(0x8);
		};

		class CAggregateSceneObject /*: public CSceneObject*/
		{
		public:
			MEM_PAD(0x120);
			int count;
			MEM_PAD(0x4);
			CAggregateSceneObjectData* data;
		};

		class CMeshDrawPrimitive_t
		{
		public:
			MEM_PAD(0x18);
			CAggregateSceneObject* m_pObject;
			CMaterial2* m_pMaterial;
			MEM_PAD(0x28);
			Color_t m_rgba;
		};

		const uint32_t count = *reinterpret_cast<uint32_t*>(reinterpret_cast<uintptr_t>(a1) + 0x30);
		if (count == 0 || count > 0x100000)
			return;

		for (uint32_t i = 0; i < count; ++i)
		{
			CMeshDrawPrimitive_t* meshDraw = (CMeshDrawPrimitive_t*)(reinterpret_cast<uintptr_t>(v10) + (0x68 * i));
			if (!meshDraw)
				continue;

				// Particles, e.g. molotov
				if (classname.find(CS_XOR("CParticleObjectDesc")) != std::string::npos)
				{
					meshDraw->m_rgba = C_GET(ColorPickerVar_t, Vars.colParticles).colValue;
				}

			// World modulation
			if (classname.find(CS_XOR("CAnimatableSceneObjectDesc")) != std::string::npos && meshDraw->m_pMaterial != nullptr)
			{
				const char* szMaterialName = meshDraw->m_pMaterial->GetName();
				if (szMaterialName != nullptr && std::string_view(szMaterialName).find("props") != std::string::npos)
					meshDraw->m_rgba = C_GET(ColorPickerVar_t, Vars.colProps).colValue;
			}

				if (classname.find(CS_XOR("CBaseSceneObjectDesc")) != std::string::npos)
				{
					meshDraw->m_rgba = C_GET(ColorPickerVar_t, Vars.colMisc).colValue;
				}

			if (classname.find(CS_XOR("CAggregateSceneObjectDesc")) != std::string::npos && meshDraw->m_pObject != nullptr && meshDraw->m_pObject->data != nullptr)
			{
				const int nObjectCount = meshDraw->m_pObject->count;
				if (nObjectCount <= 0 || nObjectCount > 0x100000)
					continue;
				const Color_t colWorld = C_GET(ColorPickerVar_t, Vars.colWorld).colValue;
				for (int j = 0; j < nObjectCount; ++j)
					meshDraw->m_pObject->data[j].m_rgba = colWorld;
			}
		}
	}
	__except (EXCEPTION_EXECUTE_HANDLER)
	{
	}
}

void H::RenderBatchList(void* a1)
{
	const auto oOriginal = hkRenderBatchList.GetOriginal();
	if (a1 != nullptr && C_GET(bool, Vars.bWorldModulation))
		ModulateBatchList(a1);

	oOriginal(a1);
}

void CS_FASTCALL H::DrawScopeOverlay(void* rcx, void* a2)
{
	const auto oDrawScopeOverlay = hkDrawScopeOverlay.GetOriginal();
	if (C_GET(bool, Vars.bRemoveScope))
		return;

	oDrawScopeOverlay(rcx, a2);
}

float CS_FASTCALL H::GetFOV(void* pCameraServices)
{
	const auto oGetFOV = hkGetFOV.GetOriginal();
	if (pCameraServices == nullptr || !I::Engine->IsInGame() || !I::Engine->IsConnected())
		return oGetFOV(pCameraServices);
	if (SDK::LocalController == nullptr || !SDK::LocalController->IsPawnAlive())
		return oGetFOV(pCameraServices);
	if (C_GET(bool, Vars.bRemoveScope))
		return C_GET(int, Vars.nFOV);

	if (SDK::LocalPawn != nullptr && SDK::LocalPawn->IsScoped())
		return oGetFOV(pCameraServices);
	else
		return C_GET(int, Vars.nFOV);
}

void* CS_FASTCALL H::OnAddEntity(CGameEntitySystem* pThis, CEntityInstance* pInstance, CBaseHandle hHandle)
{
	const auto oOriginal = hkOnAddEntity.GetOriginal();
	if (pInstance == nullptr || !hHandle.IsValid())
		return oOriginal(pThis, pInstance, hHandle);

	SchemaClassInfoData_t* entityInfo = nullptr;
	pInstance->GetSchemaClassInfo(&entityInfo);
	if (entityInfo == nullptr)
		return oOriginal(pThis, pInstance, hHandle);

	const char* szName = entityInfo->szName;
	if (szName == nullptr)
		return oOriginal(pThis, pInstance, hHandle);

	const FNV1A_t uHashedName = FNV1A::Hash(szName);

	switch (uHashedName)
	{
	case FNV1A::HashConst("CCSPlayerController"):
	{
		CCSPlayerController* controller = I::GameResourceService->pGameEntitySystem->Get<CCSPlayerController>(hHandle);
		if (controller == nullptr)
			return oOriginal(pThis, pInstance, hHandle);

		SDK::PlayerControllers.push_back(controller);
	}
	break;
	case FNV1A::HashConst("C_SmokeGrenadeProjectile"):
	{
		C_SmokeGrenadeProjectile* smoke = I::GameResourceService->pGameEntitySystem->Get<C_SmokeGrenadeProjectile>(hHandle);
		if (smoke == nullptr)
			return oOriginal(pThis, pInstance, hHandle);

		smokeProjectiles.push_back(smoke);
	}
	break;
	}

	return oOriginal(pThis, pInstance, hHandle);
}

void CS_FASTCALL H::OnRemoveEntity(CGameEntitySystem* pThis, CEntityInstance* pInstance, CBaseHandle hHandle)
{
	const auto oOriginal = hkOnRemoveEntity.GetOriginal();
	if (pInstance == nullptr || !hHandle.IsValid())
		return oOriginal(pThis, pInstance, hHandle);

	SchemaClassInfoData_t* entityInfo = nullptr;
	pInstance->GetSchemaClassInfo(&entityInfo);
	if (entityInfo == nullptr)
		return oOriginal(pThis, pInstance, hHandle);

	const char* szName = entityInfo->szName;
	if (szName == nullptr)
		return oOriginal(pThis, pInstance, hHandle);

	const FNV1A_t uHashedName = FNV1A::Hash(szName);

	switch (uHashedName)
	{
	case FNV1A::HashConst("CCSPlayerController"):
	{
		CCSPlayerController* controller = I::GameResourceService->pGameEntitySystem->Get<CCSPlayerController>(hHandle);
		if (controller == nullptr)
			return oOriginal(pThis, pInstance, hHandle);

		auto& vec = SDK::PlayerControllers;
		auto it = std::find(vec.begin(), vec.end(), controller);
		if (it != vec.end())
			vec.erase(it);
	}
	break;

	case FNV1A::HashConst("C_SmokeGrenadeProjectile"):
	{
		C_SmokeGrenadeProjectile* smoke = I::GameResourceService->pGameEntitySystem->Get<C_SmokeGrenadeProjectile>(hHandle);
		if (smoke == nullptr)
			return oOriginal(pThis, pInstance, hHandle);

		auto& vec = smokeProjectiles;
		auto it = std::find(vec.begin(), vec.end(), smoke);
		if (it != vec.end())
			vec.erase(it);
	}
	break;
	}

	oOriginal(pThis, pInstance, hHandle);
}
