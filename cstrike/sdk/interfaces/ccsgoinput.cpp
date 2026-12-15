#include "ccsgoinput.h"
#include "../entity.h"
#include "../../core/patterns.h"

CUserCmd* CCSGOInput::GetUserCmd()
{
	// cs2-universal-offsets build14201 chain (disasm-verified):
	// GetUserCmdSequence = manager()+0x5910; GetControllerCmd(rcx, seq) = slot seq%150*0x98 validated by [slot+8]==seq.
	using GetUserCmdSequenceFn = unsigned int(__fastcall*)(int);
	static auto GetUserCmdSequence = reinterpret_cast<GetUserCmdSequenceFn>(MEM::FindPattern(CLIENT_DLL, PATTERNS::GET_USER_CMD_BASE_OFFSET));
	if (!GetUserCmdSequence)
		return nullptr;

	using GetControllerCmdFn = CUserCmd*(__fastcall*)(void*, unsigned int);
	static auto GetControllerCmd = reinterpret_cast<GetControllerCmdFn>(MEM::FindPattern(CLIENT_DLL, PATTERNS::GET_USER_CMD_ARRAY));
	if (!GetControllerCmd)
		return nullptr;

	auto controller = CCSPlayerController::GetLocalPlayerController();
	if (!controller)
		return nullptr;

	const unsigned int sequenceNumber = GetUserCmdSequence(-1);
	return GetControllerCmd(controller, sequenceNumber);
}
