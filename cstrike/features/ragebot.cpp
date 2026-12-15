#include "ragebot.h"
#include "rage/antiaim.h"
#include "rage/rage.h"
#include "../utilities/log.h"

void F::RAGEBOT::OnMove(CUserCmd* pCmd, CBaseUserCmdPB* pBaseCmd, CCSPlayerController* pLocalController, C_CSPlayerPawn* pLocalPawn)
{
	// ponytail: bisect 1x — ultima tag antes do crash = culprit
	#define RSTEP(n) static bool s_rs_##n{}; if(!s_rs_##n){s_rs_##n=true;L_PRINT(LOG_INFO)<<"RAGEBOT: " #n;}
	RSTEP(antiaim_start)
	ANTIAIM::OnMove(pCmd, pBaseCmd, pLocalController, pLocalPawn);
	RSTEP(antiaim_done) RSTEP(rage_start)
	RAGE::OnMove(pCmd, pBaseCmd, pLocalController, pLocalPawn);
	RSTEP(rage_done)
}
