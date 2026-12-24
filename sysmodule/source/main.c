#include <3ds.h>
#include <math.h>
#include <string.h>

#define SAMPLE_RATE 16000
#define RING_SAMPLES 4096
#define SERVICE_NAME "tcord:v"

static Handle g_srv_handle = 0;
static u8* g_pcm_buf = NULL;
static volatile bool g_running = true;
static volatile bool g_tone_active = false;
static volatile bool g_mic_locked = false;

static void play_test_tone_ring(void) {
    g_pcm_buf = (u8*)linearAlloc(RING_SAMPLES * sizeof(s16));
    if (!g_pcm_buf) return;

    s16* samples = (s16*)g_pcm_buf;
    for (int i = 0; i < RING_SAMPLES; i++) {
        double t = (double)i / (double)SAMPLE_RATE;
        samples[i] = (s16)(sin(2.0 * 3.141592653589793 * 440.0 * t) * 4000.0);
    }

    u32 paddr = osConvertVirtToPhys(g_pcm_buf);
    CSND_SetPlayState(8, 0);
    CSND_SetBlock(8, 1, paddr, paddr, RING_SAMPLES * sizeof(s16), 0,
                  CSND_LOOP_ENABLE | CSND_ENCODING_PCM16 | CSND_NO_Interp,
                  SAMPLE_RATE, 0x8000, 0x8000);
    CSND_SetPlayState(8, 1);
    csndExecCmds(false);
}

static void stop_test_tone_ring(void) {
    CSND_SetPlayState(8, 0);
    csndExecCmds(false);
    if (g_pcm_buf) {
        linearFree(g_pcm_buf);
        g_pcm_buf = NULL;
    }
}

static void handle_ipc_command(u32* cmdbuf) {
    u32 cmd = cmdbuf[0] >> 16;
    cmdbuf[0] = IPC_MakeHeader(0, 1, 0);
    cmdbuf[1] = 0;

    switch (cmd) {
        case 1: // Tone ON
            if (!g_tone_active) {
                play_test_tone_ring();
                g_tone_active = true;
            }
            break;
        case 2: // Tone OFF
            if (g_tone_active) {
                stop_test_tone_ring();
                g_tone_active = false;
            }
            break;
        case 3: // Lock mic:u
            if (!g_mic_locked && R_SUCCEEDED(micInit(NULL, 0x1000))) {
                g_mic_locked = true;
            }
            break;
        case 4: // Unlock mic:u
            if (g_mic_locked) {
                micExit();
                g_mic_locked = false;
            }
            break;
        default:
            cmdbuf[1] = (u32)-1;
            break;
    }
}

int main(void) {
    srvInit();
    csndInit();

    if (R_FAILED(srvRegisterService(&g_srv_handle, SERVICE_NAME, 4))) {
        csndExit();
        srvExit();
        return 1;
    }

    Handle handles[2] = { g_srv_handle, 0 };
    int handle_count = 1;
    Handle session = 0;

    while (g_running) {
        s32 index = -1;
        Result rc = svcWaitSynchronizationN(&index, handles, handle_count, false, U64_MAX);
        if (R_FAILED(rc)) break;

        if (index == 0) {
            if (R_SUCCEEDED(svcAcceptSession(&session, g_srv_handle))) {
                if (handle_count == 1) {
                    handles[1] = session;
                    handle_count = 2;
                } else {
                    svcCloseHandle(session);
                }
            }
        } else if (index == 1) {
            s32 reply_target = 0;
            u32* cmdbuf = getThreadCommandBuffer();
            rc = svcReplyAndReceive(&reply_target, &handles[1], 1, reply_target);
            if (R_SUCCEEDED(rc)) {
                handle_ipc_command(cmdbuf);
                svcReplyAndReceive(&reply_target, &handles[1], 1, handles[1]);
            } else {
                svcCloseHandle(handles[1]);
                handles[1] = 0;
                handle_count = 1;
            }
        }
    }

    stop_test_tone_ring();
    if (g_mic_locked) micExit();
    if (session) svcCloseHandle(session);
    srvUnregisterService(SERVICE_NAME);
    csndExit();
    srvExit();
    return 0;
}
