#include "ccsgoinput.h"
#include "../entity.h"
#include "../../core/patterns.h"
#include "../../utilities/log.h"

CUserCmd* CCSGOInput::GetUserCmd()
{
	using GetControllerCmdFn = CUserCmd*(__fastcall*)(void*, unsigned int);
	// GetUserCmdSequence rcx = controller vivo (caller real 0xb67152: mov rcx,rax), nao slot. Passar 0 = crash AV.
	using GetUserCmdSeqFn = unsigned int(__fastcall*)(void*);
	static auto GetControllerCmd = reinterpret_cast<GetControllerCmdFn>(MEM::FindPattern(CLIENT_DLL, PATTERNS::GET_USER_CMD_ARRAY));
	static auto GetUserCmdSequence = reinterpret_cast<GetUserCmdSeqFn>(MEM::FindPattern(CLIENT_DLL, PATTERNS::GET_COMMAND_INDEX_CALL));

	auto controller = CCSPlayerController::GetLocalPlayerController();
	const unsigned int commandNumber = controller ? GetUserCmdSequence(controller) : 0U;
	if (!controller)
		return nullptr;
	auto* result = GetControllerCmd(controller, commandNumber);
	return result;
}
