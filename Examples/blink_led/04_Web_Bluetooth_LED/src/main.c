#include "HAL.h"

#define LED GPIO_Pin_8
#define START_DEVICE 1
#define NAME "CH582F LED"
// 77320001-9c12-48db-8c60-0d64b1d31001 in BLE wire order.
// The control characteristic uses 77320002 with the same suffix.
#define UUID_BYTES(id) 0x01,0x10,0xd3,0xb1,0x64,0x0d,0x60,0x8c,0xdb,0x48,0x12,0x9c,id,0x00,0x32,0x77

__attribute__((aligned(4))) uint32_t MEM_BUF[BLE_MEMHEAP_SIZE / 4];
static uint8_t serviceId[] = {UUID_BYTES(1)};
static uint8_t controlId[] = {UUID_BYTES(2)};
static gattAttrType_t service = {sizeof serviceId, serviceId};
static uint8_t properties = GATT_PROP_WRITE;
static uint8_t led;
static gattAttribute_t attrs[] = {
    {{ATT_BT_UUID_SIZE, primaryServiceUUID}, GATT_PERMIT_READ, 0, (uint8_t *)&service},
    {{ATT_BT_UUID_SIZE, characterUUID}, GATT_PERMIT_READ, 0, &properties},
    {{sizeof controlId, controlId}, GATT_PERMIT_WRITE, 0, &led}
};

static uint8_t write_led(uint16_t connection, gattAttribute_t *attr,
                         uint8_t *value, uint16_t length, uint16_t offset, uint8_t method)
{
    if (attr->handle != attrs[2].handle) return ATT_ERR_ATTR_NOT_FOUND;
    if (offset) return ATT_ERR_INVALID_OFFSET;
    if (length != 1) return ATT_ERR_INVALID_VALUE_SIZE;
    if (*value > 1) return ATT_ERR_INVALID_VALUE;
    led = *value;
    if (led) GPIOA_ResetBits(LED);
    else GPIOA_SetBits(LED);
    return SUCCESS;
}

static gattServiceCBs_t callbacks = {.pfnWriteAttrCB = write_led};
static uint8_t advertising[] = {
    2, GAP_ADTYPE_FLAGS, 0x06,
    17, GAP_ADTYPE_128BIT_COMPLETE, UUID_BYTES(1)
};
static uint8_t scan[] = {
    sizeof(NAME), GAP_ADTYPE_LOCAL_NAME_COMPLETE,
    'C','H','5','8','2','F',' ','L','E','D'
};

static void advertise(void)
{
    uint8_t enable = TRUE;
    GAPRole_SetParameter(GAPROLE_ADVERT_ENABLED, sizeof enable, &enable);
}

static void state_changed(gapRole_States_t state, gapRoleEvent_t *event)
{
    if ((state & GAPROLE_STATE_ADV_MASK) == GAPROLE_WAITING) advertise();
}

static gapRolesCBs_t role = {.pfnStateChange = state_changed};
static gapBondCBs_t bonds;
static uint16_t process(uint8_t task, uint16_t events)
{
    if (events & SYS_EVENT_MSG) {
        uint8_t *msg = tmos_msg_receive(task);
        if (msg) tmos_msg_deallocate(msg);
        return events ^ SYS_EVENT_MSG;
    }
    if (events & START_DEVICE) {
        GAPRole_PeripheralStartDevice(task, &bonds, &role);
        return events ^ START_DEVICE;
    }
    return 0;
}

__HIGH_CODE __attribute__((noinline))
static void run_scheduler(void)
{
    for (;;) TMOS_SystemProcess();
}

int main(void)
{
    SetSysClock(CLK_SOURCE_PLL_60MHz);
    GPIOA_SetBits(LED);
    GPIOA_ModeCfg(LED, GPIO_ModeOut_PP_5mA);
    CH58X_BLEInit();
    HAL_Init();
    GAPRole_PeripheralInit();
    uint8_t task = TMOS_ProcessEventRegister(process);
    advertise();
    GAPRole_SetParameter(GAPROLE_ADVERT_DATA, sizeof advertising, advertising);
    GAPRole_SetParameter(GAPROLE_SCAN_RSP_DATA, sizeof scan, scan);
    GGS_AddService(GATT_ALL_SERVICES);
    GATTServApp_AddService(GATT_ALL_SERVICES);
    GGS_SetParameter(GGS_DEVICE_NAME_ATT, sizeof(NAME)-1, NAME);
    if (GATTServApp_RegisterService(attrs, GATT_NUM_ATTRS(attrs),
                                   GATT_MAX_ENCRYPT_KEY_SIZE, &callbacks) != SUCCESS) {
        for (;;) {
            GPIOA_InverseBits(LED);
            DelayMs(100);
        }
    }
    tmos_set_event(task, START_DEVICE);
    run_scheduler();
}
