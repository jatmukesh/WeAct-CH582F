#include "HAL.h"
#include "config.h"
#include "led_service.h"
#include "command_parser.h"

static uint8_t service_id[] = {UUID_BYTES(1)};
static uint8_t control_id[] = {UUID_BYTES(2)};
static gattAttrType_t service = {sizeof service_id, service_id};
static uint8_t properties = GATT_PROP_WRITE;
static uint8_t value;
static gattAttribute_t attrs[] = {
    {{ATT_BT_UUID_SIZE, primaryServiceUUID}, GATT_PERMIT_READ, 0, (uint8_t *)&service},
    {{ATT_BT_UUID_SIZE, characterUUID}, GATT_PERMIT_READ, 0, &properties},
    {{sizeof control_id, control_id}, GATT_PERMIT_WRITE, 0, &value}
};

static uint8_t receive(uint16_t connection, gattAttribute_t *attr,
                       uint8_t *data, uint16_t len, uint16_t offset, uint8_t method)
{
    if (attr->handle != attrs[2].handle) return ATT_ERR_ATTR_NOT_FOUND;
    if (offset) return ATT_ERR_INVALID_OFFSET;
    return parser_feed(data, len) ? SUCCESS : ATT_ERR_INVALID_VALUE;
}

bool register_led_service(void)
{
    static gattServiceCBs_t callbacks = {.pfnWriteAttrCB = receive};
    return GATTServApp_RegisterService(attrs, GATT_NUM_ATTRS(attrs),
               GATT_MAX_ENCRYPT_KEY_SIZE, &callbacks) == SUCCESS;
}
