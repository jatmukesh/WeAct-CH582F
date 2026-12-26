"use strict";
const serviceId = "77320001-9c12-48db-8c60-0d64b1d31001";
const controlId = "77320002-9c12-48db-8c60-0d64b1d31001";
const connect = document.querySelector("#connect");
const statusText = document.querySelector("#status");
const on = document.querySelector("#on");
const off = document.querySelector("#off");
let device, control;

function render(message, busy = false) {
  statusText.textContent = message;
  connect.textContent = control ? "Disconnect" : "Connect Bluetooth";
  connect.disabled = busy;
  on.disabled = off.disabled = busy || !control;
}

function reset(message) {
  if (device) {
    device.removeEventListener("gattserverdisconnected", disconnected);
    if (device.gatt.connected) device.gatt.disconnect();
  }
  device = control = undefined;
  delete document.body.dataset.led;
  render(message);
}

function disconnected() {
  reset("Disconnected. Reconnect to send a command.");
}

connect.onclick = async () => {
  if (control) return disconnected();
  render("Choose CH582F LED.", true);
  try {
    device = await navigator.bluetooth.requestDevice({filters: [{services: [serviceId]}]});
    const selected = device;
    selected.addEventListener("gattserverdisconnected", disconnected);
    const server = await selected.gatt.connect();
    const service = await server.getPrimaryService(serviceId);
    const characteristic = await service.getCharacteristic(controlId);
    if (device !== selected) return;
    control = characteristic;
    render("Connected. Choose On or Off.");
  } catch (error) {
    reset(error.name === "NotFoundError" ? "Device unavailable or selection cancelled." : error.message);
  }
};

async function send(value) {
  const target = control;
  if (!target) return;
  render("Sending…", true);
  try {
    await target.writeValueWithResponse(Uint8Array.of(value));
    if (control !== target) return;
    document.body.dataset.led = value ? "on" : "off";
    render(value ? "On acknowledged." : "Off acknowledged.");
  } catch (error) {
    if (control === target) reset("Write failed. " + error.message);
  }
}
on.onclick = () => send(1);
off.onclick = () => send(0);

if (!window.isSecureContext || !navigator.bluetooth) {
  render("Open localhost or HTTPS in a Web Bluetooth browser such as Chrome or Edge.", true);
}
