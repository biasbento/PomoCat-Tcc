// Web Bluetooth para o pomoCat. Requer Chrome/Edge em contexto seguro (localhost/HTTPS).
const SERVICE_UUID = '7b6f0001-8f2a-4d9b-a2c1-6f6d6f436174';
const DATA_UUID = '7b6f0002-8f2a-4d9b-a2c1-6f6d6f436174';
const $ = (id) => document.getElementById(id);
let device = null;
let server = null;
let characteristic = null;

function status(message) { $('status').textContent = message; }
function showPayload(payload) {
  $('studyMinutes').textContent = `${payload.studyMinutes} min`;
  $('shortBreakMinutes').textContent = `${payload.shortBreakMinutes} min`;
  $('longBreakMinutes').textContent = `${payload.longBreakMinutes} min`;
  $('repetitions').textContent = payload.repetitions;
  $('rawData').textContent = JSON.stringify(payload, null, 2);
}
function decodeValue(value) {
  const text = new TextDecoder().decode(value);
  const data = JSON.parse(text);
  for (const key of ['studyMinutes', 'shortBreakMinutes', 'longBreakMinutes', 'repetitions']) {
    if (!Number.isFinite(Number(data[key]))) throw new Error(`Campo invalido: ${key}`);
  }
  showPayload(data);
}

$('connectButton').addEventListener('click', async () => {
  if (!('bluetooth' in navigator)) {
    status('Este navegador nao oferece Web Bluetooth. Use Chrome ou Edge em computador.');
    return;
  }
  try {
    status('Procurando PomoCat...');
    device = await navigator.bluetooth.requestDevice({
      filters: [{ name: 'PomoCat' }],
      optionalServices: [SERVICE_UUID]
    });
    device.addEventListener('gattserverdisconnected', () => {
      status('PomoCat desconectado.');
      $('connectButton').disabled = false;
      $('disconnectButton').disabled = true;
    });
    status('Conectando...');
    server = await device.gatt.connect();
    const service = await server.getPrimaryService(SERVICE_UUID);
    characteristic = await service.getCharacteristic(DATA_UUID);
    const value = await characteristic.readValue();
    decodeValue(value);
    try {
      await characteristic.startNotifications();
      characteristic.addEventListener('characteristicvaluechanged', event => decodeValue(event.target.value));
    } catch (notificationError) {
      // A leitura inicial continua valida mesmo se o navegador nao aceitar notificacoes.
      console.warn('Notificacoes BLE indisponiveis:', notificationError);
    }
    status('Conectado! Os quatro valores foram recebidos. A tela final sera exibida no PomoCat.');
    $('connectButton').disabled = true;
    $('disconnectButton').disabled = false;
  } catch (error) {
    console.error(error);
    status(`Falha na conexao: ${error.message}`);
  }
});

$('disconnectButton').addEventListener('click', () => {
  if (device?.gatt?.connected) device.gatt.disconnect();
});
