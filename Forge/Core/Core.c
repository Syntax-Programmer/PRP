#include "Core.h"

/* ----  COMPONENTS ---- */

STD_Rslt ComponentRegister(FECS_Ctx                 *pCtx,
                           FECS_ComponentCreateInfo *pCreate_info,
                           FECS_ComponentId         *pId) {
    STD_Rslt code =
        CONT_ArrayPushUnchecked(pCtx->pComponents, &pCreate_info->size);
    if (code == STD_SUCCESS) {
        *pId = CONT_ArrayLen(pCtx->pComponents) - 1;
    }

    return code;
}

/* ----  SYSTEMS ---- */

STD_Rslt SystemRegister(FECS_Ctx *pCtx, FECS_SystemCreateInfo *pCreate_info,
                        FECS_SystemId *pId) {
    FECS_System system = {.count       = pCreate_info->count,
                          .pFunc       = pCreate_info->pFunc,
                          .pUsed_comps = nullptr};

    system.pUsed_comps = malloc(sizeof(FECS_ComponentId) * pCreate_info->count);
    if (!system.pUsed_comps) {
        return STD_ERR_OOM;
    }
    FECS_ComponentId max_id = CONT_ArrayLen(pCtx->pComponents) - 1;
    for (STD_Size idx = 0; idx < pCreate_info->count; idx++) {
        if (pCreate_info->pUsed_comps[idx] > max_id) {
            free(system.pUsed_comps);
            return STD_ERR_INV_ARG;
        }
        system.pUsed_comps[idx] = pCreate_info->pUsed_comps[idx];
    }

    STD_Rslt code = CONT_ArrayPushUnchecked(pCtx->pSystems, &system);
    if (code == STD_SUCCESS) {
        *pId = CONT_ArrayLen(pCtx->pSystems) - 1;
    }

    return code;

    return STD_SUCCESS;
}

STD_Rslt SystemFreeInternals(void *pSystem, void *) {
    FECS_System *ptr = (FECS_System *)pSystem;

    free(ptr->pUsed_comps);

    return STD_SUCCESS;
}
