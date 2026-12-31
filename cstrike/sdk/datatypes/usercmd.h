#pragma once

// used: QAngle_t
#include <cstddef> // offsetof asserts
#include "qangle.h"
#include "../../core/patterns.h"
// used: MEM_PAD
#include "../../utilities/memory.h"
// used: memalloc
#include "../../core/interfaces.h"
#include "../interfaces/imemalloc.h"

// @source: server.dll
enum ECommandButtons : std::uint64_t
{
	IN_ATTACK = 1 << 0,
	IN_JUMP = 1 << 1,
	IN_DUCK = 1 << 2,
	IN_FORWARD = 1 << 3,
	IN_BACK = 1 << 4,
	IN_USE = 1 << 5,
	IN_LEFT = 1 << 7,
	IN_RIGHT = 1 << 8,
	IN_MOVELEFT = 1 << 9,
	IN_MOVERIGHT = 1 << 10,
	IN_SECOND_ATTACK = 1 << 11,
	IN_RELOAD = 1 << 13,
	IN_SPEED = 1 << 16,
	IN_JOYAUTOSPRINT = 1 << 17,
	IN_SHOWSCORES = 1ULL << 33,
	IN_ZOOM = 1ULL << 34,
	IN_LOOKATWEAPON = 1ULL << 35
};

// compiled protobuf messages and looked at what bits are used in them
enum ESubtickMoveStepBits : std::uint32_t
{
	MOVESTEP_BITS_BUTTON = 0x1U,
	MOVESTEP_BITS_PRESSED = 0x2U,
	MOVESTEP_BITS_WHEN = 0x4U,
	MOVESTEP_BITS_ANALOG_FORWARD_DELTA = 0x8U,
	MOVESTEP_BITS_ANALOG_LEFT_DELTA = 0x10U,
	MOVESTEP_BITS_ANALOG_PITCH_DELTA = 0x20U,
	MOVESTEP_BITS_ANALOG_YAW_DELTA = 0x40U
};

enum EInputHistoryBits : std::uint32_t
{
	// @source: botox valve/structs/c_user_cmd.h:29-46 (ordem = ordem dos campos do proto)
	INPUT_HISTORY_BITS_VIEWANGLES = 0x00000001u,
	INPUT_HISTORY_BITS_CL_INTERP = 0x00000002u,
	INPUT_HISTORY_BITS_SV_INTERP0 = 0x00000004u,
	INPUT_HISTORY_BITS_SV_INTERP1 = 0x00000008u,
	INPUT_HISTORY_BITS_PLAYER_INTERP = 0x00000010u,
	INPUT_HISTORY_BITS_SHOOTPOSITION = 0x00000020u,
	INPUT_HISTORY_BITS_TARGETHEADPOSITIONCHECK = 0x00000040u,
	INPUT_HISTORY_BITS_TARGETABSPOSITIONCHECK = 0x00000080u,
	INPUT_HISTORY_BITS_TARGETANGCHECK = 0x00000100u,
	INPUT_HISTORY_BITS_RENDERTICKCOUNT = 0x00000200u,
	INPUT_HISTORY_BITS_RENDERTICKFRACTION = 0x00000400u,
	INPUT_HISTORY_BITS_PLAYERTICKCOUNT = 0x00000800u,
	INPUT_HISTORY_BITS_PLAYERTICKFRACTION = 0x00001000u,
	INPUT_HISTORY_BITS_FRAMENUMBER = 0x00002000u,
	INPUT_HISTORY_BITS_TARGETENTINDEX = 0x00004000u
};

enum EButtonStatePBBits : uint32_t
{
	BUTTON_STATE_PB_BITS_BUTTONSTATE1 = 0x1U,
	BUTTON_STATE_PB_BITS_BUTTONSTATE2 = 0x2U,
	BUTTON_STATE_PB_BITS_BUTTONSTATE3 = 0x4U
};

enum EBaseCmdBits : std::uint32_t
{
	BASE_BITS_MOVE_CRC = 0x1U,
	BASE_BITS_BUTTONPB = 0x2U,
	BASE_BITS_VIEWANGLES = 0x4U,
	BASE_BITS_EXEC_NOTES = 0x8U,
	BASE_BITS_COMMAND_NUMBER = 0x10U,
	BASE_BITS_CLIENT_TICK = 0x20U,
	BASE_BITS_FORWARDMOVE = 0x40U,
	BASE_BITS_LEFTMOVE = 0x80U,
	BASE_BITS_UPMOVE = 0x100U,
	BASE_BITS_IMPULSE = 0x200U,
	BASE_BITS_WEAPON_SELECT = 0x400U,
	BASE_BITS_RANDOM_SEED = 0x800U,
	BASE_BITS_MOUSEDX = 0x1000U,
	BASE_BITS_MOUSEDY = 0x2000U,
	BASE_BITS_PREDICTION = 0x4000U,
	BASE_BITS_CONSUMED_SERVER_ANGLE = 0x8000U,
	BASE_BITS_CMD_FLAGS = 0x10000U,
	BASE_BITS_ENTITY_HANDLE = 0x20000U
};

enum ECSGOUserCmdBits : std::uint32_t
{
	CSGOUSERCMD_BITS_BASECMD = 0x1U,
	CSGOUSERCMD_BITS_LEFTHAND = 0x2U,
	CSGOUSERCMD_BITS_BODYFX = 0x4U,
	CSGOUSERCMD_BITS_HEADFX = 0x8U,
	CSGOUSERCMD_BITS_KILLRAGDOLLS = 0x10U,
	CSGOUSERCMD_BITS_ATTACK1START = 0x20U,
	CSGOUSERCMD_BITS_ATTACK2START = 0x40U
};

template <typename T>
struct RepeatedPtrField_t
{
	struct Rep_t
	{
		int nAllocatedSize;
		T* tElements[(std::numeric_limits<int>::max() - 2 * sizeof(int)) / sizeof(void*)];
	};

	void* pArena;
	int nCurrentSize;
	int nTotalSize;
	Rep_t* pRep;

	// @ida: #STR: "cl: CreateMove clamped invalid attack h" go down a bit and you will find it
	// @ida: #STR: "cl: CreateMove - Invalid player history [ %d, %d, %.3f ] f
	template <typename T>
	T* add(T* element)
	{
		// Define the function pointer correctly
		static auto add_to_rep_addr = reinterpret_cast<T*(__fastcall*)(RepeatedPtrField_t*, T*)>(MEM::FindPattern(CLIENT_DLL, PATTERNS::ADD_TO_REP_FIELD_CALL));

		// Use the function pointer to call the function
		return add_to_rep_addr(this, element);
	}

	inline T*& operator[](int i)
	{
		return pRep->tElements[i];
	}
};

class CBasePB
{
private:
	void* VTable; // 0x0 VTABLE
public:
	// @source: botox valve/structs/c_user_cmd.h:99-121 (protobuf ABI)
	void* pInternalMetadata; // 0x8
	union
	{
		struct
		{
			std::uint32_t nHasBits; // 0x10
			std::uint32_t nCachedSize; // 0x14
		};
		std::uint64_t nCachedBits; // 0x10 como u64 (has bits + cached size juntos)
	};

	void SetBits(std::uint32_t nBits)
	{
		nHasBits |= nBits;
	}

	void ClearBits(std::uint32_t nBits)
	{
		nHasBits &= ~nBits;
	}
};

static_assert(sizeof(CBasePB) == 0x18);
static_assert(offsetof(CBasePB, nHasBits) == 0x10);

class CMsgQAngle : public CBasePB
{
public:
	QAngle_t angValue; // 0x18
};

static_assert(sizeof(CMsgQAngle) == 0x28);

class CMsgVector : public CBasePB
{
public:
	Vector4D_t vecValue; // 0x18
};

static_assert(sizeof(CMsgVector) == 0x28);

class CCSGOInterpolationInfoPB : public CBasePB
{
public:
	float flFraction; // 0x18
	int nSrcTick; // 0x1C
	int nDstTick; // 0x20
};

static_assert(sizeof(CCSGOInterpolationInfoPB) == 0x28);

class CCSGOInterpolationInfoPB_CL : public CBasePB
{
public:
	float flFraction; // 0x18
};

static_assert(sizeof(CCSGOInterpolationInfoPB_CL) == 0x20);

class CCSGOInputHistoryEntryPB : public CBasePB
{
public:
	class CMsgQAngle* pViewAngles; //0x0018
	class CCSGOInterpolationInfoPB_CL* cl_interp; //0x0020
	class CCSGOInterpolationInfoPB* sv_interp0; //0x0028
	class CCSGOInterpolationInfoPB* sv_interp1; //0x0030
	class CCSGOInterpolationInfoPB* player_interp; //0x0038
	class CMsgVector* pShootPosition; //0x0040
	class CMsgVector* pTargetHeadPositionCheck; //0x0048
	class CMsgVector* pTargetAbsPositionCheck; //0x0050
	class CMsgQAngle* pTargetAngPositionCheck; //0x0058
	int32_t nRenderTickCount; //0x0060
	float flRenderTickFraction; //0x0064
	int32_t nPlayerTickCount; //0x0068
	float flPlayerTickFraction; //0x006C
	int32_t nFrameNumber; //0x0070
	int32_t nTargetEntIndex; //0x0074

	// proto New factories: fn(arena) — arena==nullptr allocates; caller passes entry arena ([rcx+0x28] of owning PB in game code)
	CMsgQAngle* CreateQAngle(void* pArena = nullptr)
	{
		using fOriginal = CMsgQAngle*(CS_FASTCALL*)(void*);
		static auto oOriginal = reinterpret_cast<fOriginal>(MEM::FindPattern(CLIENT_DLL, PATTERNS::CREATE_QANGLE_MSG));
		return oOriginal(pArena);
	}

	CMsgVector* CreateVector(void* pArena = nullptr)
	{
		using fOriginal = CMsgVector*(CS_FASTCALL*)(void*);
		static auto oOriginal = reinterpret_cast<fOriginal>(MEM::FindPattern(CLIENT_DLL, PATTERNS::CREATE_VECTOR_MSG));
		return oOriginal(pArena);
	}

	CCSGOInterpolationInfoPB_CL* CreateInterpCL(void* pArena = nullptr)
	{
		using fOriginal = CCSGOInterpolationInfoPB_CL*(CS_FASTCALL*)(void*);
		static auto oOriginal = reinterpret_cast<fOriginal>(MEM::FindPattern(CLIENT_DLL, PATTERNS::CREATE_INTERPCL));
		return oOriginal(pArena);
	}

	CCSGOInterpolationInfoPB* CreateInterp(void* pArena = nullptr)
	{
		using fOriginal = CCSGOInterpolationInfoPB*(CS_FASTCALL*)(void*);
		static auto oOriginal = reinterpret_cast<fOriginal>(MEM::FindPattern(CLIENT_DLL, PATTERNS::CREATE_INTERP));
		return oOriginal(pArena);
	}
};

static_assert(sizeof(CCSGOInputHistoryEntryPB) == 0x78);

struct CInButtonStatePB : CBasePB
{
	std::uint64_t nValue;
	std::uint64_t nValueChanged;
	std::uint64_t nValueScroll;
};

static_assert(sizeof(CInButtonStatePB) == 0x30);

struct CSubtickMoveStep : CBasePB
{
public:
	std::uint64_t nButton; // 0x18
	bool bPressed; // 0x20
	MEM_PAD(0x3);
	float flWhen; // 0x24
	float flAnalogForwardDelta; // 0x28
	float flAnalogLeftDelta; // 0x2C
	float flPitchDelta; // 0x30
	float flYawDelta; // 0x34
};

static_assert(sizeof(CSubtickMoveStep) == 0x38);

class CBaseUserCmdPB : public CBasePB
{
public:
	// CS2 build 14201 (cs2-universal-offsets engine/cbaseusercmdpb.h)
	RepeatedPtrField_t<CSubtickMoveStep> subtickMovesField; // 0x18
	std::string* strMoveCrc; // 0x30
	CInButtonStatePB* pInButtonState; // 0x38
	CMsgQAngle* pViewAngles; // 0x40
	void* pExecutionNotes; // 0x48
	std::int32_t nLegacyCommandNumber; // 0x50
	std::int32_t nClientTick; // 0x54
	float flForwardMove; // 0x58
	float flSideMove; // 0x5C
	float flUpMove; // 0x60
	std::int32_t nImpulse; // 0x64
	std::int32_t nWeaponSelect; // 0x68
	std::int32_t nRandomSeed; // 0x6C
	std::int32_t nMousedX; // 0x70
	std::int32_t nMousedY; // 0x74
	// @source: botox valve/structs/c_user_cmd.h:210-215
	std::uint32_t nPredictionOffsetTicksX256; // 0x78
	std::uint32_t nConsumedServerAngleChanges; // 0x7C
	std::int32_t nCmdFlags; // 0x80
	std::uint16_t nPawnEntityHandle; // 0x84
	MEM_PAD(0x2);

	CSubtickMoveStep* AddSubtickMove()
	{
		using fn_add_subtick_move_step = CSubtickMoveStep* (__fastcall*)(void*);
		static fn_add_subtick_move_step fn_create_new_subtick_move_step = reinterpret_cast<fn_add_subtick_move_step>(MEM::GetAbsoluteAddress(MEM::FindPattern(CLIENT_DLL, PATTERNS::ADD_SUBTICK_MOVE_STEP_CALL), 0x1));

		if (subtickMovesField.pRep && subtickMovesField.nCurrentSize < subtickMovesField.pRep->nAllocatedSize)
			return subtickMovesField.pRep->tElements[subtickMovesField.nCurrentSize++];

		CSubtickMoveStep* subtick = fn_create_new_subtick_move_step(nullptr);
		subtickMovesField.add(subtick);

		return subtick;
	}

	void WriteButtonEvent(std::uint64_t button, bool pressed, float when) noexcept
	{
		auto subtick = this->AddSubtickMove();
		subtick->nButton = button;
		subtick->bPressed = pressed;
		subtick->flWhen = when;
		subtick->SetBits(ESubtickMoveStepBits::MOVESTEP_BITS_BUTTON);
		subtick->SetBits(ESubtickMoveStepBits::MOVESTEP_BITS_PRESSED);
		subtick->SetBits(ESubtickMoveStepBits::MOVESTEP_BITS_WHEN);
	}

	void RemoveButtonEvent(std::uint64_t button) noexcept
	{
		if (subtickMovesField.pRep)
		{
			for (int i{}; i < subtickMovesField.nCurrentSize; i++)
				if (auto step_move = subtickMovesField[i]; step_move && step_move->nButton == button)
					step_move->nButton = 0;
		}
	}

	void PressButton(std::uint64_t button) noexcept
	{
		float frac = I::GlobalVars->flTickFraction1;
		// botox c_user_cmd.cpp:124-131 — um evento de press só (release não vai no subtick)
		this->WriteButtonEvent(button, true, frac);
	}

	int CalculateCmdCRCSize()
	{
		return MEM::CallVFunc<int, 7U>(this);
	}
};

static_assert(sizeof(CBaseUserCmdPB) == 0x88);

class CCSGOUserCmdPB
{
public:
	// @source: botox valve/structs/c_user_cmd.h:231-242 (head = CBasePB)
	void* VTable; // 0x0
	void* pInternalMetadata; // 0x8
	union
	{
		struct
		{
			std::uint32_t nHasBits; // 0x10
			std::uint32_t nCachedSize; // 0x14
		};
		std::uint64_t nCachedBits;
	};
	RepeatedPtrField_t<CCSGOInputHistoryEntryPB> inputHistoryField; // 0x18
	CBaseUserCmdPB* pBaseCmd; // 0x30
	bool bLeftHandDesired; // 0x38
	bool bIsPredictingBodyShotFx; // 0x39
	bool bIsPredictingHeadShotFx; // 0x3A
	bool bIsPredictingKillRagdolls; // 0x3B
	std::int32_t nAttack1StartHistoryIndex; // 0x3C
	std::int32_t nAttack2StartHistoryIndex; // 0x40
	MEM_PAD(0x4); // 0x44 reserved; proto Impl_ has no attack3 (blegacy manual atk3@0x3C was wrong)

	void CheckAndSetBits(std::uint32_t nBits)
	{
		if (!(nHasBits & nBits))
			nHasBits |= nBits;
	}
};
static_assert(sizeof(CCSGOUserCmdPB) == 0x48);

struct CInButtonState
{
public:
	// build 14202 (cs2-sdk engine/cusercmd.h): slot head @0x0, sem vtable.
	// nValueChanged/nValueScroll são aliases legados dos slots reais queuedDown/queuedChange
	// (o código antigo lia/escrevia esses nomes; os unions mantêm compat sem tocar nos call sites).
	std::uint64_t nValue; // 0x00 pressed (down) mask
	union
	{
		std::uint64_t nButtonsQueuedDown; // 0x08 bits forçados DOWN neste cmd (subtick)
		std::uint64_t nValueChanged; // nome legado -> mesmo slot
	};
	union
	{
		std::uint64_t nButtonsQueuedChange; // 0x10 bits que MUDARAM neste cmd (gate subtick)
		std::uint64_t nValueScroll; // nome legado -> mesmo slot
	};
};
static_assert(sizeof(CInButtonState) == 0x18);

class CUserCmd
{
public:
	// @source: build 14202 cs2-sdk engine/cusercmd.h — slot do ring 0x440 (o layout 0x98/botox estava defasado:
	// csgoUserCmd@0x10 media lixo e pBaseCmd lia m_pSubtickData como ponteiro — subtick/PB quebrados)
	CInButtonState nButtons; // 0x00 (pressed@0, queuedDown@8, queuedChange@0x10)
	QAngle_t angViewAngles; // 0x18 pitch/yaw/roll resolvidos do cmd
	MEM_PAD(0x8); // 0x24..0x2C
	std::int32_t nSubtickCount; // 0x2C
	void* pSubtickData; // 0x30 dados dos subtick move-steps do slot
	MEM_PAD(0x38); // 0x38..0x70
	CCSGOUserCmdPB csgoUserCmd; // 0x70 protobuf embutido (0x48)
	MEM_PAD(0x378); // 0xB8..0x430
	float flMouseDX; // 0x430
	float flMouseDY; // 0x434
	MEM_PAD(0x8); // 0x438..0x440 fim do slot

	CCSGOInputHistoryEntryPB* GetInputHistoryEntry(int nIndex)
	{
		if (nIndex < 0 || nIndex >= csgoUserCmd.inputHistoryField.pRep->nAllocatedSize || nIndex >= csgoUserCmd.inputHistoryField.nCurrentSize)
			return nullptr;
		return csgoUserCmd.inputHistoryField.pRep->tElements[nIndex];
	}

	// viewInfo layout proven from game fill fn @client 0xCF7CF0 invoked by Add: {int tick@0,float frac@4,int tick2@8,float frac2@C,float angX@10,angY@14,angZ@18,float shootX@1C,shootY@20,shootZ@24}
	struct ViewInfo_t
	{
		int nTick{};
		float flFrac{};
		int nTick2{};
		float flFrac2{};
		float flAngX{};
		float flAngY{};
		float flAngZ{};
		float flShootX{};
		float flShootY{};
		float flShootZ{};
	};

	// game Add @client 0xCDAA70: fn(&csgoUserCmd, entry*, bool, viewInfo* (xmm3), float when, ptr arg6)
	// REUSES existing history element + writes count+1 when capacity free, else allocs entry + appends to rep.
	// Fills entry internally; manual rage fill after this overwrites fields.
	CCSGOInputHistoryEntryPB* AddInputHistoryEntry(const ViewInfo_t& viewInfo = ViewInfo_t{}, bool bActive = false, float flWhen = 0.f, void* pArg6 = nullptr)
	{
		using fNewEntry = CCSGOInputHistoryEntryPB*(CS_FASTCALL*)(void*);
		static auto oNewEntry = reinterpret_cast<fNewEntry>(MEM::FindPattern(CLIENT_DLL, PATTERNS::CREATE_INPUT_HISTORY_ENTRY));
		using fOriginal = CCSGOInputHistoryEntryPB*(CS_FASTCALL*)(void*, CCSGOInputHistoryEntryPB*, bool, const ViewInfo_t*, float, void*);
		static auto oOriginal = reinterpret_cast<fOriginal>(MEM::FindPattern(CLIENT_DLL, PATTERNS::ADD_INPUT_HISTORY_ENTRY));
		CCSGOInputHistoryEntryPB* pEntry = oNewEntry(nullptr);
		return oOriginal(&csgoUserCmd, pEntry, bActive, &viewInfo, flWhen, pArg6);
	}

	void ClearInputHistory()
	{
		for (int i = 0; i < csgoUserCmd.inputHistoryField.pRep->nAllocatedSize; i++)
		{
			if (csgoUserCmd.inputHistoryField.pRep->tElements[i])
			{
				I::MemAlloc->Free(csgoUserCmd.inputHistoryField.pRep->tElements[i]);
				csgoUserCmd.inputHistoryField.pRep->tElements[i] = nullptr;
			}
		}
		csgoUserCmd.inputHistoryField.nCurrentSize = 0;
		csgoUserCmd.inputHistoryField.nTotalSize = 0;
		csgoUserCmd.inputHistoryField.pRep->nAllocatedSize = 0;
	}

	// @source: botox valve/structs/c_user_cmd.cpp:34-67
	void SetButton(std::uint64_t button, bool down)
	{
		const bool bHeld = (nButtons.nValue & button) != 0;
		if (bHeld != down)
			nButtons.nButtonsQueuedChange ^= button;
		if (down)
			nButtons.nValue |= button;
		else
			nButtons.nValue &= ~button;
		SyncButtonsPB();
	}

	// mirrors CreateMove tail: field set + has-bit when non-zero, else zeroed + bit cleared
	void SyncButtonsPB()
	{
		CBaseUserCmdPB* pBase = csgoUserCmd.pBaseCmd;
		if (!pBase || !pBase->pInButtonState)
			return;
		CInButtonStatePB* pPb = pBase->pInButtonState;
		const std::uint64_t values[3] = { nButtons.nValue, nButtons.nButtonsQueuedChange, 0 };
		std::uint64_t* fields[3] = { &pPb->nValue, &pPb->nValueChanged, &pPb->nValueScroll };
		for (int i = 0; i < 3; i++)
		{
			*fields[i] = values[i];
			if (values[i])
				pPb->SetBits(1u << i);
			else
				pPb->ClearBits(1u << i);
		}
		pBase->SetBits(EBaseCmdBits::BASE_BITS_BUTTONPB);
	}

	void SetSubTickAngle(const QAngle_t& angView)
	{
		if (!csgoUserCmd.inputHistoryField.pRep)
			return;
		for (int i = 0; i < csgoUserCmd.inputHistoryField.pRep->nAllocatedSize; i++)
		{
			CCSGOInputHistoryEntryPB* pInputEntry = this->GetInputHistoryEntry(i);
			if (!pInputEntry || !pInputEntry->pViewAngles)
				continue;
			pInputEntry->pViewAngles->angValue = angView;
			pInputEntry->SetBits(EInputHistoryBits::INPUT_HISTORY_BITS_VIEWANGLES);
		}
	}
};
static_assert(sizeof(CUserCmd) == 0x440);
static_assert(offsetof(CUserCmd, csgoUserCmd) == 0x70);
static_assert(offsetof(CUserCmd, nButtons) == 0x0);
