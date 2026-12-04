#include "Forge.h"
#include "Forge/Core/Core.h"
#include "Forge/Scene/Scene.h"

static FECS_Ctx *pCtx = nullptr;

/* ----  COMPONENTS ---- */

STD_API STD_Rslt STD_CALL FECS_ComponentRegister(
    FECS_ComponentCreateInfo *pCreate_info, FECS_ComponentId *pId) {
    if (!pId) {
        return STD_ERR_INV_ARG;
    }
    *pId = FECS_INVALID_ID;
    if (!pCreate_info || pCreate_info->size == 0) {
        return STD_ERR_INV_ARG;
    }

    return ComponentRegister(pCtx, pCreate_info, pId);
}

/* ----  SYSTEMS ---- */

STD_API STD_Rslt STD_CALL
FECS_SystemRegister(FECS_SystemCreateInfo *pCreate_info, FECS_SystemId *pId) {
    if (!pId) {
        return STD_ERR_INV_ARG;
    }
    *pId = FECS_INVALID_ID;
    if (!pCreate_info || pCreate_info->count == 0 ||
        pCreate_info->pFunc == nullptr ||
        pCreate_info->pUsed_comps != nullptr) {
        return STD_ERR_INV_ARG;
    }

    return SystemRegister(pCtx, pCreate_info, pId);
}
