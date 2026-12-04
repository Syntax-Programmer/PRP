#ifndef DEF_FECS_FORGE_
#define DEF_FECS_FORGE_

#ifdef __cplusplus
extern "C" {
#endif

#include "Defs.h"

/* ----  COMPONENTS ---- */

STD_API STD_Rslt STD_CALL FECS_ComponentRegister(
    FECS_ComponentCreateInfo *pCreate_info, FECS_ComponentId *pId);

/* ----  SYSTEMS ---- */

STD_API STD_Rslt STD_CALL
FECS_SystemRegister(FECS_SystemCreateInfo *pCreate_info, FECS_SystemId *pId);

#ifdef __cplusplus
}
#endif

#endif
