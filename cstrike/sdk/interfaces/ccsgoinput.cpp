#include "ccsgoinput.h"
#include "../entity.h"
#include "../../core/patterns.h"
#include "../../utilities/log.h"

CUserCmd* CCSGOInput::GetUserCmd()
{
	// Slot lookup do jogo: GetControllerCmd(controller, seq) valida
	// cmd->nCommandNumber@+0x8 == seq (ring 150 x 0x98).
	using GetControllerCmdFn = CUserCmd*(__fastcall*)(void*, unsigned int);
	static auto GetControllerCmd = reinterpret_cast<GetControllerCmdFn>(MEM::FindPattern(CLIENT_DLL, PATTERNS::GET_USER_CMD_ARRAY));

	auto controller = CCSPlayerController::GetLocalPlayerController();
	// seq atual direto do CCSGOInput (blegacyatt get_current), sem chamar fn do meio.
	const int commandNumber = *reinterpret_cast<const int*>(reinterpret_cast<std::uintptr_t>(this) + kCommandNumber);
	static bool s_bLoggedNull = false;
	if (!controller)
	{
		if (!s_bLoggedNull) { s_bLoggedNull = true; L_PRINT(LOG_INFO) << "GetUserCmd: controller nullptr, seq=" << commandNumber << " GetControllerCmd=" << (void*)GetControllerCmd; }
		return nullptr;
	}
	auto* result = GetControllerCmd(controller, static_cast<unsigned int>(commandNumber));
	if (!result && !s_bLoggedNull) { s_bLoggedNull = true; L_PRINT(LOG_INFO) << "GetUserCmd: GetControllerCmd nullptr, ctrl=" << (void*)controller << " seq=" << commandNumber; }
	return result;
}
