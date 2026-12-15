#include "ccsgoinput.h"
#include "../entity.h"
#include "../../core/patterns.h"

CUserCmd* CCSGOInput::GetUserCmd()
{
	// Slot lookup do jogo: GetControllerCmd(controller, seq) valida
	// cmd->nCommandNumber@+0x8 == seq (ring 150 x 0x98).
	using GetControllerCmdFn = CUserCmd*(__fastcall*)(void*, unsigned int);
	static auto GetControllerCmd = reinterpret_cast<GetControllerCmdFn>(MEM::FindPattern(CLIENT_DLL, PATTERNS::GET_USER_CMD_ARRAY));

	auto controller = CCSPlayerController::GetLocalPlayerController();
	if (!controller)
		return nullptr;

	// seq atual direto do CCSGOInput (blegacyatt get_current), sem chamar fn do meio.
	const int commandNumber = *reinterpret_cast<const int*>(reinterpret_cast<std::uintptr_t>(this) + kCommandNumber);
	return GetControllerCmd(controller, static_cast<unsigned int>(commandNumber));
}
