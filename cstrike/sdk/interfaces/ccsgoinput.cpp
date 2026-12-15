#include "ccsgoinput.h"
#include "../entity.h"
#include "../../core/patterns.h"
#include "../../utilities/log.h"

CUserCmd* CCSGOInput::GetUserCmd()
{
	using GetControllerCmdFn = CUserCmd*(__fastcall*)(void*, unsigned int);
	using GetUserCmdSeqFn = unsigned int(__fastcall*)(int);
	static auto GetControllerCmd = reinterpret_cast<GetControllerCmdFn>(MEM::FindPattern(CLIENT_DLL, PATTERNS::GET_USER_CMD_ARRAY));
	static auto GetUserCmdSequence = reinterpret_cast<GetUserCmdSeqFn>(MEM::FindPattern(CLIENT_DLL, PATTERNS::GET_COMMAND_INDEX_CALL));

	auto controller = CCSPlayerController::GetLocalPlayerController();
	const unsigned int commandNumber = GetUserCmdSequence(0);
	static bool s_bLoggedNull = false;
	if (!controller)
	{
		if (!s_bLoggedNull) { s_bLoggedNull = true; L_PRINT(LOG_INFO) << "GetUserCmd: controller nullptr, this=" << reinterpret_cast<std::uintptr_t>(this) << " seq=" << commandNumber; }
		return nullptr;
	}
	auto* result = GetControllerCmd(controller, commandNumber);
	if (!result && !s_bLoggedNull) { s_bLoggedNull = true; L_PRINT(LOG_INFO) << "GetUserCmd: GetControllerCmd nullptr, this=" << reinterpret_cast<std::uintptr_t>(this) << " ctrl=" << reinterpret_cast<std::uintptr_t>(controller) << " seq=" << commandNumber << " vtbl=" << *reinterpret_cast<std::uintptr_t*>(this); }
	return result;
}
