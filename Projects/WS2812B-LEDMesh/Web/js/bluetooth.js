'use strict';
const radio = (() => {
  const service = '77320101-9c12-48db-8c60-0d64b1d31001';
  const command = '77320102-9c12-48db-8c60-0d64b1d31001';
  let device, characteristic, busy = false;
  const queue = [];
  function disconnect(message = 'Disconnected') {
    queue.length = 0;
    characteristic = null;
    if (device) {
      device.removeEventListener('gattserverdisconnected', lost);
      if (device.gatt.connected) device.gatt.disconnect();
      device = null;
    }
    connection(false, message);
  }
  function lost() { disconnect('Connection lost. Preview is still available.'); }
  async function connect() {
    if (characteristic) return disconnect();
    if (!window.isSecureContext || !navigator.bluetooth)
      return notice('Preview mode. Use Chrome or Edge on localhost or HTTPS for Bluetooth.');
    $('#connect').disabled = true;
    try {
      device = await navigator.bluetooth.requestDevice({filters:[{services:[service]}]});
      const selected = device;
      selected.addEventListener('gattserverdisconnected', lost);
      const server = await selected.gatt.connect();
      const profile = await server.getPrimaryService(service);
      const target = await profile.getCharacteristic(command);
      if (selected !== device) return;
      characteristic = target;
      connection(true, 'Connected. Sending current design.');
      sync();
    } catch (e) {
      disconnect(e.name === 'NotFoundError' ? 'No device selected.' : e.message);
    } finally { $('#connect').disabled = false; }
  }
  function send(data, key = '') {
    if (!characteristic) return;
    const bytes = typeof data === 'string' ? new TextEncoder().encode(data) : data;
    if (key) {
      const old = queue.findIndex(item => item.key === key);
      if (old >= 0 && (key !== 'art' || old === queue.length-1)) queue.splice(old, 1);
    }
    queue.push({bytes, key});
    drain();
  }
  async function drain() {
    if (busy) return;
    busy = true;
    while (queue.length && characteristic) {
      const target = characteristic;
      const {bytes} = queue.shift();
      try {
        for (let pos = 0; pos < bytes.length && target === characteristic; pos += 19) {
          const part = bytes.subarray(pos, pos + 19);
          const header = pos / 19 | (pos + 19 >= bytes.length ? 128 : 0);
          await target.writeValueWithResponse(Uint8Array.of(header, ...part));
        }
      } catch (e) {
        if (target === characteristic) disconnect('Write failed. Reconnect to sync. ' + e.message);
      }
    }
    busy = false;
  }
  return {connect, send};
})();

