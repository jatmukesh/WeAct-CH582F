#include "HAL.h"
#include "ble_peripheral.h"
#include "led_service.h"
#include "command_parser.h"
#include "animation_manager.h"

enum { START = 1, FRAME = 2 };
static uint8_t advert[] = {2, GAP_ADTYPE_FLAGS, 6, 17, GAP_ADTYPE_128BIT_COMPLETE, UUID_BYTES(1)};
static uint8_t scan[] = {sizeof(DEVICE_NAME), GAP_ADTYPE_LOCAL_NAME_COMPLETE,
                         'L','i','g','h','t','C','r','a','f','t'};

static void advertise(void)
{
    uint8_t enabled = TRUE;
    GAPRole_SetParameter(GAPROLE_ADVERT_ENABLED, sizeof enabled, &enabled);
}

static void changed(gapRole_States_t state, gapRoleEvent_t *event)
{
    if ((state & GAPROLE_STATE_ADV_MASK) == GAPROLE_WAITING) {
        parser_reset();
        advertise();
    }
}

static uint16_t process(uint8_t task, uint16_t events)
{
    static gapRolesCBs_t role = {.pfnStateChange = changed};
    static gapBondCBs_t bonds;
    if (events & SYS_EVENT_MSG) {
        uint8_t *msg = tmos_msg_receive(task);
        if (msg) tmos_msg_deallocate(msg);
        return events ^ SYS_EVENT_MSG;
    }
    if (events & START) {
        GAPRole_PeripheralStartDevice(task, &bonds, &role);
        return events ^ START;
    }
    if (events & FRAME) {
        tmos_start_task(task, FRAME, MS1_TO_SYSTEM_TIME(FRAME_MS));
        animation_tick();
        return events ^ FRAME;
    }
    return 0;
}

void peripheral_init(void)
{
    GAPRole_PeripheralInit();
    uint8_t task = TMOS_ProcessEventRegister(process);
    GAPRole_SetParameter(GAPROLE_ADVERT_DATA, sizeof advert, advert);
    GAPRole_SetParameter(GAPROLE_SCAN_RSP_DATA, sizeof scan, scan);
    GGS_AddService(GATT_ALL_SERVICES);
    GATTServApp_AddService(GATT_ALL_SERVICES);
    GGS_SetParameter(GGS_DEVICE_NAME_ATT, sizeof(DEVICE_NAME)-1, DEVICE_NAME);
    if (register_led_service()) {
        advertise();
        tmos_set_event(task, START | FRAME);
    } else {
        LightCraft_SetPixelXY(0, 0, 255, 0, 0);
        LightCraft_Show();
    }
}
