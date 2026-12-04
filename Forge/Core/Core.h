#ifndef DEF_FECS_CORE_
#define DEF_FECS_CORE_

#ifdef __cplusplus
extern "C" {
#endif

#include "Core/Containers/Array/Array.h"
#include "Forge/Defs.h"

/* ----  INTERNAL CONTEXT ---- */

typedef struct FECS_Ctx {
    CONT_Array *pComponents;
    CONT_Array *pSystems;
} FECS_Ctx;

/* ----  COMPONENTS ---- */

typedef struct FECS_Component {
    STD_Size size;
    // FECS_Name name;
} FECS_Component;

STD_Rslt ComponentRegister(FECS_Ctx                 *pCtx,
                           FECS_ComponentCreateInfo *pCreate_info,
                           FECS_ComponentId         *pId);

/* ----  SYSTEMS ---- */

typedef struct FECS_System {
    void (*pFunc)(const FECS_SystemInternals *, void *pUser_data);
    STD_Size          count;
    FECS_ComponentId *pUsed_comps;
    // FECS_Name         name;
} FECS_System;

STD_Rslt SystemRegister(FECS_Ctx *pCtx, FECS_SystemCreateInfo *pCreate_info,
                        FECS_SystemId *pId);

STD_Rslt SystemFreeInternals(void *pSystem, void *);

#ifdef __cplusplus
}
#endif

#endif
