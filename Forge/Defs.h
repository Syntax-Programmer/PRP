#ifndef DEF_FECS_DEFS_
#define DEF_FECS_DEFS_

#ifdef __cplusplus
extern "C" {
#endif

#include "Core/Diagnostics/Debug.h"
#include "Core/Std/Platform.h"
#include "Core/Std/Types.h"

/* ----  NAME ---- */

#define FECS_NAME_MAX_SIZE (127)

typedef char FECS_Name[FECS_NAME_MAX_SIZE + 1];

/* ----  ID SENTINEL ---- */

#define FECS_INVALID_ID ((STD_Size)~0)

/* ----  COMPONENTS ---- */

typedef STD_Size FECS_ComponentId;

typedef struct FECS_ComponentCreateInfo {
    STD_Size size;
} FECS_ComponentCreateInfo;

/* ----  SYSTEMS ---- */

typedef STD_Size FECS_SystemId;

typedef struct FECS_SystemExecInternals FECS_SystemExecInternals;

typedef STD_U64 FECS_SystemOccupancyMask;

typedef struct FECS_SystemInternals {
    FECS_SystemExecInternals *pExec_internals;
    FECS_SystemOccupancyMask  occupancy_mask;
} FECS_SystemInternals;

typedef struct FECS_SystemCreateInfo {
    void (*pFunc)(const FECS_SystemInternals *, void *pUser_data);
    STD_Size          count;
    FECS_ComponentId *pUsed_comps;
} FECS_SystemCreateInfo;

#ifdef __cplusplus
}
#endif

#endif
