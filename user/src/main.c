// nocammic: taiHEN user plugin (*ALL). Hooks SceCamera and SceAudioIn imports in the main module
// of every process and makes camera and microphone unavailable.
// NIDs: src/nids.h (generated from vita-headers db, FW 3.60). Signatures: psp2/camera.h, psp2/audioin.h.
#include <taihen.h>
#include <psp2/types.h>
#include <psp2/kernel/modulemgr.h>

#include "nids.h"

// Arbitrary negative error returned to the app (not an official SCE_* value).
#define NOCAMMIC_ERR 0x802E0001

static int h_cam_open(int devnum, void *info)    { (void)devnum; (void)info; return NOCAMMIC_ERR; }
static int h_cam_start(int devnum)               { (void)devnum; return NOCAMMIC_ERR; }
static int h_cam_read(int devnum, void *pRead)   { (void)devnum; (void)pRead; return NOCAMMIC_ERR; }

// int sceAudioInOpenPort(SceAudioInPortType, int grain, int freq, SceAudioInParam)
static int h_mic_open(int type, int grain, int freq, int param) {
  (void)type; (void)grain; (void)freq; (void)param; return NOCAMMIC_ERR;
}
static int h_mic_input(int port, void *dst)      { (void)port; (void)dst; return NOCAMMIC_ERR; }
static int h_mic_input2(int port, void *dst, int *st) { (void)port; (void)dst; (void)st; return NOCAMMIC_ERR; }
// *Close / *ReleasePort / sceCameraStop are deliberately NOT hooked: apps must be able to clean up.

typedef struct { const char *name; uint32_t nid; void *func; } hook_def_t;
static const hook_def_t defs[] = {
  { "sceCameraOpen",  NID_sceCameraOpen,  h_cam_open  },
  { "sceCameraStart", NID_sceCameraStart, h_cam_start },
  { "sceCameraRead",  NID_sceCameraRead,  h_cam_read  },
  { "sceAudioInOpenPort",        NID_sceAudioInOpenPort,        h_mic_open   },
  { "sceAudioInOpenPortForDiag", NID_sceAudioInOpenPortForDiag, h_mic_open   },
  { "sceAudioInInput",           NID_sceAudioInInput,           h_mic_input  },
  { "sceAudioInInputWithInputDeviceState", NID_sceAudioInInputWithInputDeviceState, h_mic_input2 },
};
#define N_HOOKS (sizeof(defs) / sizeof(defs[0]))

static SceUID hook_id[N_HOOKS];
static tai_hook_ref_t hook_ref[N_HOOKS];

int module_start(SceSize argc, const void *args);
void _start() __attribute__((weak, alias("module_start")));

int module_start(SceSize argc, const void *args) {
  (void)argc; (void)args;
  for (unsigned i = 0; i < N_HOOKS; i++)
    // A process that does not import the function just gets a negative id: nothing to do.
    hook_id[i] = taiHookFunctionImport(&hook_ref[i], TAI_MAIN_MODULE, TAI_ANY_LIBRARY, defs[i].nid, defs[i].func);
  return SCE_KERNEL_START_SUCCESS;
}

int module_stop(SceSize argc, const void *args) {
  (void)argc; (void)args;
  for (unsigned i = 0; i < N_HOOKS; i++)
    if (hook_id[i] >= 0) taiHookRelease(hook_id[i], hook_ref[i]);
  return SCE_KERNEL_STOP_SUCCESS;
}
