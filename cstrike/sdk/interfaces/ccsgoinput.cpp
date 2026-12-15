#include "ccsgoinput.h"
#include "../entity.h"
#include "../../core/patterns.h"

CUserCmd* CCSGOInput::GetUserCmd()
{
	// Slot lookup do jogo: GetControllerCmd(controller, seq) valida
	// cmd->nCommandNumber@+0x8 == seq (ring 150 x 0x98).
	using GetControllerCmdFn = CUserCmd*(__fastcall*)(void*, unsigned int);
	static auto GetControllerCmd = reinterpret_cast<GetControllerCmdFn>(MEM::FindPattern(CLIENT_DLL, PATTERNS::GET_USER_CMD_ARRAY));
	if (!GetControllerCmd)
		return nullptr;

	auto controller = CCSPlayerController::GetLocalPlayerController();
	if (!controller)
		return nullptr;

	// seq atual direto do CCSGOInput (blegacyatt get_current), sem chamar fn do meio.
	if (reinterpret_cast<std::uintptr_t>(this) < 0x10000)
		return nullptr;

	const int commandNumber = *reinterpret_cast<const int*>(reinterpret_cast<std::uintptr_t>(this) + kCommandNumber);
	if (commandNumber <= 0)
		return nullptr;

	auto* cmd = GetControllerCmd(controller, static_cast<unsigned int>(commandNumber));
	if (!cmd || reinterpret_cast<std::uintptr_t>(cmd) < 0x10000)
		return nullptr;

	if (cmd->nCommandNumber != commandNumber)
		return nullptr;

	return cmd;
}
