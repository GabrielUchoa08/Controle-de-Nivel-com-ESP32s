#ifndef WEB_PAGE_H
#define WEB_PAGE_H

const char MAIN_page[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="pt-br">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1">

<title>Controle de Nível</title>

<style>
body{
  margin:0;
  font-family:Arial,sans-serif;
  background:linear-gradient(135deg,#020617,#1e293b);
  color:white;
  min-height:100vh;
  display:flex;
  justify-content:center;
  align-items:center;
}

.card{
  width:92%;
  max-width:560px;
  background:rgba(255,255,255,.08);
  padding:26px;
  border-radius:24px;
  text-align:center;
  box-shadow:0 20px 40px rgba(0,0,0,.45);
}

h1{
  margin-bottom:4px;
}

.subtitulo{
  color:#cbd5e1;
  margin-bottom:18px;
}

.area-tanque{
  display:flex;
  justify-content:center;
  align-items:center;
  gap:12px;
}

.escala{
  height:260px;
  display:flex;
  flex-direction:column;
  justify-content:space-between;
  font-size:12px;
  color:#cbd5e1;
}

.tanque{
  width:145px;
  height:260px;
  border:5px solid #f8fafc;
  border-radius:18px 18px 30px 30px;
  overflow:hidden;
  position:relative;
  background:rgba(255,255,255,.08);
}

.agua{
  position:absolute;
  bottom:0;
  width:100%;
  height:0%;
  background:linear-gradient(180deg,#38bdf8,#0284c7);
  transition:.5s;
}

.percentual{
  position:absolute;
  width:100%;
  top:43%;
  font-size:34px;
  font-weight:bold;
  z-index:10;
  text-shadow:0 2px 6px #000;
}

.status{
  margin-top:18px;
  font-size:24px;
  font-weight:bold;
}

.grid{
  display:grid;
  grid-template-columns:1fr 1fr;
  gap:12px;
  margin-top:18px;
}

.info{
  background:rgba(255,255,255,.1);
  padding:14px;
  border-radius:16px;
}

.label{
  color:#cbd5e1;
  font-size:13px;
}

.valor{
  margin-top:6px;
  font-size:20px;
  font-weight:bold;
}

.painel-bomba{
  margin-top:18px;
  background:rgba(255,255,255,.12);
  border:1px solid rgba(255,255,255,.18);
  border-radius:18px;
  padding:18px;
}

.bomba-status{
  font-size:22px;
  font-weight:bold;
}

.bomba-ligada{
  color:#22c55e;
}

.bomba-desligada{
  color:#ef4444;
}

.botao-fake{
  margin-top:14px;
  width:100%;
  border:none;
  padding:15px;
  border-radius:14px;
  font-size:18px;
  font-weight:bold;
  color:#020617;
  background:#facc15;
}

.alarmes{
  margin-top:18px;
  text-align:left;
  background:rgba(15,23,42,.65);
  border-radius:16px;
  padding:14px 18px;
}

.alarmes h3{
  margin:0 0 10px 0;
}

.alarme-item{
  margin:7px 0;
}

canvas{
  margin-top:22px;
  width:100%;
  max-width:430px;
}
</style>
</head>

<body>
<div class="card">
  <h1>Controle de Nível</h1>
  <div class="subtitulo">Reservatório com ESP32</div>

  <div class="area-tanque">
    <div class="escala">
      <span>100%</span>
      <span>75%</span>
      <span>50%</span>
      <span>25%</span>
      <span>0%</span>
    </div>

    <div class="tanque">
      <div class="agua" id="agua"></div>
      <div class="percentual" id="nivel">0%</div>
    </div>
  </div>

  <div class="status" id="status">--</div>

  <div class="grid">

    <div class="info">
      <div class="label">Leitura ADC</div>
      <div class="valor" id="leitura">--</div>
    </div>

    <div class="info">
      <div class="label">Limiares</div>
      <div class="valor" id="setpoint">40% / 80%</div>
    </div>

    <div class="info">
      <div class="label">Modo</div>
      <div class="valor">AUTOMÁTICO</div>
    </div>

    <div class="info">
      <div class="label">Controle</div>
      <div class="valor">ON/OFF</div>
    </div>

  </div>

  <div class="painel-bomba">
    <div class="label">Atuador</div>
    <div class="bomba-status" id="bomba">BOMBA DESLIGADA</div>

    <button class="botao-fake" disabled>
      Controle automático pelo nível
    </button>
  </div>

  <div class="alarmes">
    <h3>Alarmes</h3>

    <div class="alarme-item" id="alarme-wifi">
      -- Wi-Fi
    </div>

    <div class="alarme-item" id="alarme-sensor">
      -- Sensor
    </div>

    <div class="alarme-item" id="alarme-nivel">
      -- Nível
    </div>
  </div>

  <canvas id="grafico" width="420" height="180"></canvas>

</div>

<script>

let historico=[];

const canvas=document.getElementById('grafico');
const ctx=canvas.getContext('2d');

async function atualizar(){

  const resposta = await fetch('/dados');
  const dados = await resposta.json();

  document.getElementById('agua').style.height =
    dados.nivel + '%';

  document.getElementById('nivel').innerText =
    dados.nivel + '%';

  const status =
    document.getElementById('status');

  status.innerText = dados.status;
  status.style.color = dados.cor;

  document.getElementById('leitura').innerText =
    dados.leitura;

  document.getElementById('setpoint').innerText =
    dados.nivelMinimo + '% / ' +
    dados.nivelMaximo + '%';

  const bomba =
    document.getElementById('bomba');

  if(dados.bomba){

    bomba.innerText =
      '● BOMBA LIGADA';

    bomba.className =
      'bomba-status bomba-ligada';

  }
  else{

    bomba.innerText =
      '● BOMBA DESLIGADA';

    bomba.className =
      'bomba-status bomba-desligada';
  }

  document.getElementById('alarme-wifi').innerText =
    dados.wifi ?
    '✓ Wi-Fi conectado' :
    '⚠ Wi-Fi desconectado';

  document.getElementById('alarme-sensor').innerText =
    dados.leitura > 0 ?
    '✓ Sensor online' :
    '⚠ Sensor sem leitura';

 if(dados.bomba){

  if(dados.nivel < dados.nivelMinimo){

    document.getElementById('alarme-nivel').innerText =
      '⚠ Nível crítico - bomba acionada';

  }
  else{

    document.getElementById('alarme-nivel').innerText =
      '✓ Reservatório em enchimento';

  }

}
else{

  document.getElementById('alarme-nivel').innerText =
    '✓ Reservatório cheio';

}

  historico.push(dados.nivel);

  if(historico.length > 20){
    historico.shift();
  }

  desenharGrafico();
}

function desenharGrafico(){

  ctx.clearRect(0,0,420,180);

  ctx.strokeStyle='#64748b';
  ctx.lineWidth=1;

  ctx.beginPath();
  ctx.moveTo(30,10);
  ctx.lineTo(30,160);
  ctx.lineTo(405,160);
  ctx.stroke();

  ctx.fillStyle='#cbd5e1';
  ctx.font='12px Arial';

  ctx.fillText('100%',0,15);
  ctx.fillText('50%',6,86);
  ctx.fillText('0%',14,164);

  if(historico.length < 2){
    return;
  }

  ctx.strokeStyle='#38bdf8';
  ctx.lineWidth=3;
  ctx.beginPath();

  for(let i=0;i<historico.length;i++){

    let x = 30 + i*(375/19);
    let y = 160 - historico[i]*1.5;

    if(i===0){
      ctx.moveTo(x,y);
    }
    else{
      ctx.lineTo(x,y);
    }
  }

  ctx.stroke();
}

setInterval(atualizar,1000);
atualizar();

</script>

</body>
</html>
)rawliteral";

#endif