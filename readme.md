# LEERWARE: CS2

## Table of Contents :scroll:
- [About](#about)
- [Contact](#contact)
- [Credits](#credits)
- [License](#license)

## About :information_source:
- Leerware is a CS2 cheat based on [Asphyxia](https://github.com/maecry/asphyxia-cs2).
- Asphyxia is a base that was intended to be a starting point. It is not a cheat itself, but rather a framework for building your own cheat.
- C++ version: 20

## Credits
- [imgui](https://github.com/ocornut/imgui) - framework
- [freetype](https://freetype.org/) - font rasterizer
- [minhook](https://github.com/TsudaKageyu/minhook) - hooking library
- [qo0:csgo](https://github.com/rollraw/qo0-csgo) - where the base was inspired
- [unknowncheats](https://www.unknowncheats.me/) - for helping build this cheat

## License

- This project is licensed under the [MIT License](https://opensource.org/licenses/mit-license.php) - see the [LICENSE](LICENSE) file for details.

---

# Achados DLLs do jogo (build 14201 / client.dll 39173784 B)

> Só o que foi verificado por bytes/disasm em
> `C:\Program Files (x86)\Steam\steamapps\common\Counter-Strike Global Offensive\game\csgo\bin\win64\client.dll`
> (.text fo->rva `+0xC00`, VA base `0x180000000`) + referências
> cs2-universal-offsets build 14201 (1034/1038 sigs).
> Útil pro dumper: copiar os strings abaixo, já testados = 1 hit no módulo certo.

## Funções novas encontradas (usar no dumper)

Todas = `fn(pArena)`: se `pArena==nullptr` aloca do tamanho e chama o ctor;
senão copia de `pArena`. Head curto é ambíguo (31 fns 0x28) — usar o string
completo de 72B (com `?` nos rel8/rel32) = **1 hit** cada.

| Nome | String (72B) | Aloca | Ctor | Uso / prova |
|---|---|---|---|---|
| `CREATE_QANGLE_MSG` | `48 89 5C 24 10 57 48 83 EC 20 33 DB 48 8B F9 48 85 C9 75 ? B9 28 00 00 00 E8 ? ? ? ? 48 85 C0 74 ? 45 33 C0 33 D2 48 8B C8 E8 ? ? ? ? 48 8B D8 48 8B C3 48 8B 5C 24 38 48 83 C4 20 5F C3 4C 8D 05 88 8D C6 01` | 0x28 | rva 0x679500 (0x678F00 fo) | `CreateQAngle`, entry+0x18. Parse tag 0x12 + fill copia viewInfo+0x10/14/18 -> +0x18/1C/20 |
| `CREATE_VECTOR_MSG` | `48 89 5C 24 10 57 48 83 EC 20 33 DB 48 8B F9 48 85 C9 75 ? B9 28 00 00 00 E8 ? ? ? ? 48 85 C0 74 ? 45 33 C0 33 D2 48 8B C8 E8 ? ? ? ? 48 8B D8 48 8B C3 48 8B 5C 24 38 48 83 C4 20 5F C3 4C 8D 05 28 83 C6 01` | 0x28 | rva 0x679560 | `CreateVector`, entry+0x40 (também +0x48/+0x50) |
| `CREATE_INTERP` | `48 89 5C 24 10 57 48 83 EC 20 33 DB 48 8B F9 48 85 C9 75 ? B9 28 00 00 00 E8 ? ? ? ? 48 85 C0 74 ? 45 33 C0 33 D2 48 8B C8 E8 ? ? ? ? 48 8B D8 48 8B C3 48 8B 5C 24 38 48 83 C4 20 5F C3 4C 8D 05 40 5F B3 01` | 0x28 | rva 0x7B0E80 | `CCSGOInterpolationInfoPB`, entry+0x28 sv0 / +0x30 sv1 / +0x38 player. Ctor `[rcx+0x18]=0,[rcx+0x1C]=-1` |
| `CREATE_INTERPCL` | `48 89 5C 24 10 57 48 83 EC 20 33 DB 48 8B F9 48 85 C9 75 ? B9 20 00 00 00 E8 ? ? ? ? 48 85 C0 74 ? 45 33 C0 33 D2 48 8B C8 E8 ? ? ? ? 48 8B D8 48 8B C3 48 8B 5C 24 38 48 83 C4 20 5F C3 4C 8D 05 00 5F B3 01` | 0x20 | rva 0x7B0EC0 | `_CL`, entry+0x20 cl_interp |
| `CREATE_INPUT_HISTORY_ENTRY` | `48 89 5C 24 10 57 48 83 EC 20 33 DB 48 8B F9 48 85 C9 75 ? B9 78 00 00 00 E8 ? ? ? ? 48 85 C0 74 ? 45 33 C0 33 D2 48 8B C8 E8 ? ? ? ? 48 8B D8 48 8B C3 48 8B 5C 24 38 48 83 C4 20 5F C3 4C 8D 05 18 60 B3 01` | 0x78 | rva 0x7B0E20 | `CCSGOInputHistoryEntryPB`, zera +0x18..+0x70, `[rcx+0x74]=-1` |

### `ADD_INPUT_HISTORY_ENTRY` (56B, 1 hit @client fo 0xCD9E70 / rva 0xCDAA70)
```
48 89 5C 24 08 48 89 6C 24 10 48 89 74 ? 18 48 89 7C ? 20 41 56 48 83 EC 40 4C 8B 51 38 45 0F B6 F0 0F 29 74 ? 30 0F 28 F3 48 8B EA 48 8B F1 4D 85 D2 74 ? 4C 63 49
```
- Assinatura: `fn(&csgoUserCmdPB(rcx), entry*(rdx), bool(r8b), viewInfo*(xmm3), float when([rsp+20]), ptr([rsp+28]))`
- `[rcx+0x38]`=rep, `[rcx+0x30]`=count, `[rcx+0x28]`=arena -> rcx tem que ser **&cmd->csgoUserCmd** (CUserCmd+0x18), NÃO o CUserCmd*.
- `rdx` = entry **já alocada** (`[rbp+0x54]=count-1`). `nullptr` aqui = crash.
- Comportamento: se rep tem espaço, reusa `rep[count]` e faz count+1; senão aloca entry e anexa (rep add @rva 0x12346D0).
- Chama fill interno (rva 0xCF7CF0) que já seta tick/frac + QAngle + Vector. Depois o rage **sobrescreve** os campos manualmente.
- Caller do jogo @fo 0xCFF263: rcx=r13, xmm3=xmm9, `[rsp+20]=xmm11` (float), `[rsp+28]=r12`, r8b 0/1 por comparação de tick.

ViewInfo que o fill lê (0x28 bytes):
```cpp
struct ViewInfo_t { // offsets
  int   nTick;    // 0x00
  float flFrac;   // 0x04
  int   nTick2;   // 0x08
  float flFrac2;  // 0x0C
  float flAngX;   // 0x10
  float flAngY;   // 0x14
  float flAngZ;   // 0x18
  float flShootX; // 0x1C
  float flShootY; // 0x20
  float flShootZ; // 0x24
};
```

### Taser
- `TASER_PARTICLE_FN` (56B, 1 hit @client fo 0xD1AE10 / rva 0xD1BA10): resolve
  `[rcx+0x38]` handle -> entidade via entitysystem, dispara
  `particles/blood_impact/impact_taser_bodyfx.vpcf` (edx=3, stack 0/0/-1/0/0).
  Assinatura nossa: `void fn(void* pawn)` — rcx = pawn (lê o handle de +0x38).
  O call-site antigo `TASER_PARTICLE_CALL` (`E8 ...`) = 0 hits, morto.

## Directs já ligados (1 hit, módulo certo)

| Nome | Módulo | String |
|---|---|---|
| `CREATE_MOVE` (hook) | client | `48 8B C4 4C 89 40 18 48 89 48 08 55 53 57 41 55` (4 args rcx,slot,bool,r9) |
| `GET_LOCAL_CONTROLLER_BY_ID` | client fo 0x969FE0 | `48 83 EC 28 83 F9 FF 75 17 48 8B 0D ? ? ? ? 48 8D 54 24 30 48 8B 01 FF 90 10 03 00 00 8B 08 48 63 C1 48 8D 0D F6 B6` — fn(-1), LEA rax array controller global 0x2536300. **Não** estender com padding `CC` (0 hits = crash) |
| `GET_LOCAL_PAWN` | client fo 0x96A020 | idem mas `4C 8D 05 B6 B6` (LEA r8 pawn array) |
| `GET_COMMAND_INDEX_CALL` / `GET_USER_CMD_BASE_OFFSET` (mesmo) | client | `48 83 EC 28 E8 ? ? ? ? 8B 80 10 59 00 00 48` = GetUserCmdSequence: manager()+0x5910 |
| `GET_USER_CMD_BASE_CALL` / `GET_USER_CMD_ARRAY` (mesmo) | client | `40 53 48 83 EC 20 8B DA E8 ? ? ? ? 4C 8B C0` = GetControllerCmd: seq%150 * 0x98, valida `[slot+8]==seq` |
| `ADD_SUBTICK_MOVE_STEP_CALL` | client | `48 89 5C 24 10 57 48 83 EC 20 33 DB 48 8B F9 48 85 C9 75 2D B9 38 00 00 00 E8 B2 42` (CreateSubtickMoveStep, aloca 0x38 se rcx null) |
| `GET_SURFACE_DATA_CALL` (direct, não call-site) | client fo 0x9E22C0 | `48 63 41 10 48 8B 0D ? ? ? ? 48 C1 E0 05 48` |
| `GET_CLIENT_INTERP_AMOUNT_CALL` | client fo 0x93EEA0 | `40 53 48 83 EC 20 48 8B D9 48 8B 0D ? ? ? ? 48 83 C1 08` = fn(pawn) float |
| `ADD_TO_REP_FIELD_CALL` (direct) | client | `48 89 5C 24 08 57 48 83 EC 20 48 8B D9 48 8B FA 48 8B 49 10` |
| `SET_MESSAGE_DATA` | client fo 0x1233580 | `48 89 5C 24 20 55 56 57 48 83 EC 30 49 8B C0 48` (serialize_move_crc; prefixo curto tem 5 hits) |
| `WRITE_MESSAGE` | client | `48 89 5C 24 08 57 48 83 EC 20 48 BF` |
| `GET_VIEW_ANGLES` | client | `8B 0D ? ? ? ? 8B D3 E8 ? ? ? ? F2 0F 10 00 F2 0F 11` |
| `CREATE_MATERIAL` | materialsystem2 fo 0x3A110 | `48 89 5C 24 08 48 89 6C 24 10 48 89 74 24 18 48 89 7C 24 20 41 56 48 81 EC 10 01 00 00 48 8B 05 ? ? ? ? 4C 8B F2 BA` — ignora rcx, rcx=nullptr OK |
| `SET_TYPE_KV3` | client fo 0x19B5E80 | `40 53 48 83 EC 30 80 FA 06 0F B6 C2 41 B9 16 00` — **lê [rcx] sem inicializar**: zerar o alloc antes |
| `LOAD_KEYVALUES` | tier0 fo 0x123EB0 | `48 89 5C 24 10 48 89 6C 24 18 48 89 7C 24 20 41 54 41 56 41 57 48 83 EC 50 4D 8B F9` |

## Offsets / vtables provados por disasm

- `GameEntitySystem_highestEntityIndex = 0x2120` (global dwGameEntitySystem = client+0x27145B0).
  Prova: getter `mov eax,[rcx+0x2120]; ret` + writer `mov [rdi+0x2120],rsi`. Não usar 0x20F0/0x20A0.
- `LocalPlayerController = client+0x2536300`, `LocalPlayerPawn = client+0x255EAB8`.
- **IEngineClient (Source2EngineToClient001, engine2.dll)**:
  `IsInGame=39` (`cmp [rax+0x230],6; jl false`), `IsConnected=40` (`cmp [rax+0x230],2; setge al`),
  `GetLocalPlayer=49`, `GetLevelName=64`, `GetLevelNameShort=65`, `GetProductVersionString=84`
  (blegacy; 83/84 são forwarders `[rax+0xA0]`/`[rax+0x98]`).
- **InputSystem (InputSystemVersion001, inputsystem.dll)**:
  slot 70 = getter relative mouse (`movzx eax,[rcx+0x4D]`), **slot 76 = setter**
  (`mov byte[rcx+0x54],dl`) — hook slot 76 estava certo; o crash era FSN/GetLocal, não o hook.
  slot 77 = getter de +0x54. `GetSDLWindow` = +0x26A8.
- has-bits usercmd (CBasePB): ATTACK1START=0x20, ATTACK2START=0x40 (BODYFX 0x4, HEADFX 0x8, KILLRAGDOLLS 0x10).
  Layout: attack1@PB+0x3C, attack2@+0x40, sizeof 0x48. **attack3 não existe** no build (0 hits ASCII).
- Struct CBasePB: vtable@0, hasBits u32@8, cachedBits u32@0xC, pad@0x10 -> campos começam @0x18.

## Não encontrados (0 hits — não usar como direct)

Call-sites `E8 ...` genéricos mortos: `SET_MESSAGE_FIELD_{INT64,FLOAT,UINT32,BOOL}_CALL`,
`PARSE_SUBTICK_VIEWANGLES_CALL`, `GET_BONE_FLAGS_CALL`, `GET_LOCAL_PLAYER_CONTROLLER_CALL`,
`GET_BONE_PARENT_CALL`, `CALC_WORLD_SPACE_BONES_CALL` (todos 0 hits).
Ambíguos: `HITBOX_TO_WORLD_TRANSFORM` (55 hits), `SET_MATERIAL_SHADER_TYPE` (20 hits, universal igual).
Schema 14 campos ausentes em TODAS as schemas do universal build14201 (offset 0 = lê vtable = crash):
`m_vRenderOrigin`, `m_bHasHeavyArmor`, `m_aimPunchAngle`, `m_aimPunchCache`,
`m_pViewModelServices`, `m_flLowerBodyYawTarget`, `m_nSurvivalTeam`,
`m_bInCrouch`, `m_nCrouchState`, `m_bInDuckJump` + classe `CHitBoxSet` inteira.
