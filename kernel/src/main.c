// nocammic_k: taiHEN KERNEL plugin (*KERNEL). Hooks the exports of the SceCamera and SceAudioin
// kernel modules, so camera and microphone are blocked for every process, system apps included.
// NIDs: src/nids.h (vita-headers db, FW 3.60). Signatures: psp2/camera.h, psp2/audioin.h, psp2kern/audioin.h.
#include <taihen.h>
#include <psp2kern/types.h>
#include <psp2kern/kernel/modulemgr.h>

#include "nids.h"

#define NOCAMMIC_ERR 0x802E0001  // arbitrary negative error, not an official SCE_* value

// The hooks only return an error and never touch their arguments (user pointers stay untouched).
static int h_cam_open(int devnum, void *info)   { (void)devnum; (void)info; return NOCAMMIC_ERR; }
static int h_cam_start(int devnum)              { (void)devnum; return NOCAMMIC_ERR; }
static int h_cam_read(int devnum, void *pRead)  { (void)devnum; (void)pRead; return NOCAMMIC_ERR; }
static int h_mic_open(int a, int b, int c, int d) { (void)a; (void)b; (void)c; (void)d; return NOCAMMIC_ERR; }
static int h_mic_input(int port, void *dst)     { (void)port; (void)dst; return NOCAMMIC_ERR; }
static int h_mic_input2(int port, void *dst, int *st) { (void)port; (void)dst; (void)st; return NOCAMMIC_ERR; }
// Close/Release/Stop functions are NOT hooked so that apps and the system can clean up.

typedef struct { const char *module; uint32_t nid; void *func; } hook_def_t;
static const hook_def_t defs[] = {
  { "SceCamera",  NID_sceCameraOpen,  h_cam_open  },
  { "SceCamera",  NID_sceCameraStart, h_cam_start },
  { "SceCamera",  NID_sceCameraRead,  h_cam_read  },
  { "SceAudioin", NID_sceAudioInOpenPort,        h_mic_open   },
  { "SceAudioin", NID_sceAudioInOpenPortForDiag, h_mic_open   },
  { "SceAudioin", NID_sceAudioInInput,           h_mic_input  },
  { "SceAudioin", NID_sceAudioInInputWithInputDeviceState, h_mic_input2 },
  { "SceAudioin", NID_ksceAudioInOpenPort,       h_mic_open   },
  { "SceAudioin", NID_ksceAudioInInput,          h_mic_input  },
};
#define N_HOOKS (sizeof(defs) / sizeof(defs[0]))

static SceUID hook_id[N_HOOKS];
static tai_hook_ref_t hook_ref[N_HOOKS];

// A failed hook is simply skipped: the plugin must never prevent the system from booting.
int module_start(SceSize argc, const void *args) {
  (void)argc; (void)args;
  for (unsigned i = 0; i < N_HOOKS; i++)
    hook_id[i] = taiHookFunctionExportForKernel(KERNEL_PID, &hook_ref[i], defs[i].module,
                                                TAI_ANY_LIBRARY, defs[i].nid, defs[i].func);
  return SCE_KERNEL_START_SUCCESS;
}

int module_stop(SceSize argc, const void *args) {
  (void)argc; (void)args;
  for (unsigned i = 0; i < N_HOOKS; i++)
    if (hook_id[i] >= 0) taiHookReleaseForKernel(hook_id[i], hook_ref[i]);
  return SCE_KERNEL_STOP_SUCCESS;
}
