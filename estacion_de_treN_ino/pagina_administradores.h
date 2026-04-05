// pagina_administradores.h
#pragma once
const char PAGINA_ADMINISTRADORES[] PROGMEM = R"HTML(<!doctype html>
<html lang="es">
<head>
<meta charset="utf-8"/>
<meta name="viewport" content="width=device-width,initial-scale=1"/>
<title>Estación — Administración</title>
<style>
  :root{
    --bg:#0b1220; --panel:#111a2b; --muted:#9fb0c3; --txt:#eaf1ff;
    --ok:#8ee6c6; --warn:#ffd37b; --err:#ffb2b2; --brand1:#00b894; --brand2:#c8a24c;
    --card:linear-gradient(180deg,rgba(255,255,255,.06),rgba(255,255,255,.03));
    --br:16px; --bd:1px solid rgba(255,255,255,.1);
  }
  .light{
    --bg:#fafafa; --panel:#ffffff; --muted:#415066; --txt:#0e1628;
    --card:linear-gradient(180deg,rgba(16,22,35,.04),rgba(16,22,35,.02));
    --bd:1px solid rgba(16,22,35,.12);
  }
  *{box-sizing:border-box} html,body{height:100%}
  body{margin:0;background:var(--bg);color:var(--txt);font-family:Inter,system-ui,Segoe UI,Roboto,Arial}
  .shell{max-width:1200px;margin:0 auto;padding:18px}
  header .bar{display:flex;align-items:center;justify-content:space-between;gap:10px}
  .brand{display:flex;align-items:center;gap:10px}
  .logo{width:34px;height:34px;border-radius:12px;background:conic-gradient(from 180deg at 50% 50%, var(--brand2), #cfd4df, var(--brand1), var(--brand2)); box-shadow:0 6px 16px rgba(200,162,76,.25)}
  h1{margin:0;font-size:20px;font-weight:800;letter-spacing:.2px}
  .toolbar{display:flex;gap:8px;flex-wrap:wrap;align-items:center}
  .btn{padding:8px 12px;border-radius:12px;border:var(--bd);background:rgba(255,255,255,.06);color:inherit;cursor:pointer}
  .btn:hover{filter:brightness(1.05)}
  .grid{display:grid;gap:14px;grid-template-columns:repeat(auto-fit,minmax(280px,1fr)); margin-top:16px}
  .card{background:var(--card);border:var(--bd);border-radius:var(--br);padding:16px}
  .title{font-size:14px;color:var(--muted);margin:0 0 8px 0}
  .big{font-size:28px;font-weight:800;line-height:1.15;margin:2px 0}
  .sub{font-size:12px;color:var(--muted)}
  .row{display:flex;align-items:center;gap:10px;flex-wrap:wrap}
  .pill{font-size:12px;padding:6px 10px;border-radius:999px;border:var(--bd);background:rgba(255,255,255,.06)}
  .mono{font-family:ui-monospace,SFMono-Regular,Menlo,Consolas,monospace}
  .barWrap{height:8px;background:rgba(255,255,255,.08);border-radius:999px;overflow:hidden}
  .bar{height:100%;background:linear-gradient(90deg,var(--brand2),var(--brand1));width:0%}
  /* overlay login */
  #lock{position:fixed;inset:0;background:rgba(0,0,0,.6);display:flex;align-items:center;justify-content:center;z-index:9999}
  #dia{background:var(--panel);border:var(--bd);border-radius:16px;padding:20px;max-width:340px;width:90%}
  #dia h2{margin-top:0}
  #pin{width:100%;padding:10px;border-radius:10px;border:var(--bd);background:rgba(255,255,255,.06);color:inherit}

  /* idioma */
  .lang{display:flex;gap:6px;align-items:center}
  .lang button{padding:6px 10px;border-radius:10px;border:var(--bd);background:rgba(255,255,255,.06);color:inherit;cursor:pointer;font-size:12px}
  .lang .act{outline:1px solid #2ee6a6}
</style>
</head>
<body>
<div id="lock">
  <div id="dia">
    <h2 id="t-acc">Acceso Administradores</h2>
    <p id="t-ing">Ingresá el PIN para continuar.</p>
    <input id="pin" maxlength="8" placeholder="PIN" type="password" inputmode="numeric" autofocus />
    <div class="row" style="margin-top:10px">
      <button class="btn" id="t-entrar" onclick="login()">Entrar</button>
    </div>
    <p id="msgError" class="sub" style="color:#ffb2b2;margin-top:8px;display:none">PIN incorrecto</p>
  </div>
</div>

<div class="shell" style="filter:blur(5px)" id="app">
  <header>
    <div class="bar">
      <div class="brand">
        <div class="logo" aria-hidden="true"></div>
        <div>
          <h1 id="t-title">Estación — Administración</h1>
          <div class="sub">IP: <span id="ip" class="mono">—</span> • RTC: <span id="rtc" class="mono">--</span></div>
        </div>
      </div>
      <div class="toolbar">
        <button id="theme" class="btn">Tema claro</button>
        <div class="lang">
          <button id="b-es" class="act" onclick="setLang('es')">ES</button>
          <button id="b-en" onclick="setLang('en')">EN (UK)</button>
          <button id="b-pt" onclick="setLang('pt')">PT</button>
        </div>
      </div>
    </div>
  </header>

  <div class="grid">

    <!-- Resumen -->
    <section class="card">
      <p class="title" id="t-res">Resumen</p>
      <div class="row">
        <span class="pill">B1: <span id="b1">—</span></span>
        <span class="pill">B2: <span id="b2">—</span></span>
        <span class="pill" id="t-buz">Buzzer: </span><span class="pill" id="buz">—</span>
        <span class="pill" id="t-far">Farol: </span><span class="pill" id="farol">—</span>
      </div>
      <div class="sub" style="margin-top:6px" id="t-ldr">LDR: <span id="ldr_pct">—</span>% (ADC <span id="ldr_adc" class="mono">—</span>)</div>
      <div class="barWrap"><div id="ldr_bar" class="bar"></div></div>
    </section>

    <!-- Barreras -->
    <section class="card">
      <p class="title" id="t-barr">Barreras</p>
      <div class="row">
        <div>
          <div class="sub" id="t-b1">Barrera 1</div>
          <button class="btn" onclick="barrier(1,'down')" id="t-bajar1">Bajar</button>
          <button class="btn" onclick="barrier(1,'up')" id="t-subir1">Subir</button>
        </div>
        <div>
          <div class="sub" id="t-b2">Barrera 2</div>
          <button class="btn" onclick="barrier(2,'down')" id="t-bajar2">Bajar</button>
          <button class="btn" onclick="barrier(2,'up')" id="t-subir2">Subir</button>
        </div>
      </div>
      <div class="sub" id="t-auto5">Al usar estos controles, el automático se ignora durante 5 s.</div>
    </section>

    <!-- Buzzer -->
    <section class="card">
      <p class="title">Buzzer</p>
      <div class="row">
        <button class="btn" onclick="buzzer(-1)" id="t-auto">Auto</button>
        <button class="btn" onclick="buzzer(1)" id="t-on">ON</button>
        <button class="btn" onclick="buzzer(0)" id="t-off">OFF</button>
      </div>
    </section>

    <!-- Farol -->
    <section class="card">
      <p class="title" id="t-farol">Farol (LED)</p>
      <div class="row">
        <button class="btn" onclick="farol(-1)" id="t-auto2">Auto</button>
        <button class="btn" onclick="farol(1)" id="t-on2">ON</button>
        <button class="btn" onclick="farol(0)" id="t-off2">OFF</button>
      </div>
    </section>

    <!-- Display I2C -->
    <section class="card">
      <p class="title" id="t-disp">Display I2C (16×2)</p>
      <div class="row" style="width:100%">
        <input id="msg" class="btn" style="flex:1" placeholder="Mensaje de alerta..."/>
        <button class="btn" onclick="enviar()" id="t-enviar">Enviar</button>
        <button class="btn" onclick="borrar()" id="t-borrar">Borrar</button>
      </div>
      <div class="sub" id="t-dur">Duración 7 s. Si el texto es largo, se trunca a 16 caracteres.</div>
    </section>

  </div>
</div>

<script>
// Tema
const themeBtn = document.getElementById('theme');
function setTheme(light){
  document.body.classList.toggle('light', !!light);
  themeBtn.textContent = document.body.classList.contains('light') ? "Tema oscuro" : "Tema claro";
  try{ localStorage.setItem('adm_theme', document.body.classList.contains('light')?'light':'dark'); }catch(_){}
}
setTheme((localStorage.getItem('adm_theme')||'dark')==='light');
themeBtn.addEventListener('click', ()=>setTheme(!document.body.classList.contains('light')));

// Login PIN (fix: usar template literals + no-store + manejar Enter)
const lock = document.getElementById('lock');
const app  = document.getElementById('app');
const msgErr = document.getElementById('msgError');

async function login(){
  const pinRaw = document.getElementById('pin').value||"";
  const pin = pinRaw.trim();
  try{
    const r = await fetch(`/api/checkpin?pin=${encodeURIComponent(pin)}`, {cache:'no-store'});
    if (r.status === 200){
      lock.style.display='none';
      app.style.filter='none';
      msgErr.style.display='none';
      try{ localStorage.setItem('adm_ok','1'); }catch(_){}
      pull(); setInterval(pull,1000);
    } else {
      msgErr.style.display='block';
    }
  }catch(e){
    msgErr.style.display='block';
  }
}

// Enter en el campo PIN
document.getElementById('pin').addEventListener('keydown', (e)=>{
  if(e.key === 'Enter'){ e.preventDefault(); login(); }
});

// Si ya se validó antes
if (localStorage.getItem('adm_ok')==='1'){
  lock.style.display='none';
  app.style.filter='none';
  pull(); setInterval(pull,1000);
}

// Controles (fix: template literals)
async function barrier(id,action){ await fetch(`/api/barrier?id=${id}&action=${action}`); }
async function buzzer(mode){ await fetch(`/api/buzzer?mode=${mode}`); }
async function farol(mode){ await fetch(`/api/farol?mode=${mode}`); }
async function enviar(){
  const v = document.getElementById('msg').value||"";
  await fetch(`/api/display?msg=${encodeURIComponent(v)}`);
}
async function borrar(){ await fetch('/api/display/clear', {method:'POST'}); }

// Estado
const el = id => document.getElementById(id);
async function pull(){
  try{
    const r = await fetch('/api/status',{cache:'no-store'});
    const j = await r.json();
    el('ip').textContent   = j.ip || "—";
    el('rtc').textContent  = j.rtc || "--";
    el('b1').textContent   = (j.ang1===0)?"BAJA":"ALTA";
    el('b2').textContent   = (j.ang2===0)?"BAJA":"ALTA";
    el('buz').textContent  = j.buzzer?"ON":"OFF";
    el('farol').textContent= j.farol?"ON":"OFF";
    el('ldr_adc').textContent = j.ldr ?? 0;
    const pct = (typeof j.ldr_pct==="number")? j.ldr_pct : Math.round((j.ldr||0)*100/4095);
    el('ldr_pct').textContent = pct;
    el('ldr_bar').style.width = Math.max(0,Math.min(100,pct))+"%";
  }catch(e){}
}

/* ====== Idiomas: ES / EN (UK) / PT ====== */
const I18N = {
  es:{
    acc:"Acceso Administradores", ing:"Ingresá el PIN para continuar.", entrar:"Entrar",
    title:"Estación — Administración", temaClaro:"Tema claro", temaOscuro:"Tema oscuro",
    res:"Resumen", buzLab:"Buzzer: ", farLab:"Farol: ", ldr:"LDR:",
    barr:"Barreras", b1:"Barrera 1", b2:"Barrera 2", bajar:"Bajar", subir:"Subir", auto5:"Al usar estos controles, el automático se ignora durante 5 s.",
    auto:"Auto", on:"ON", off:"OFF",
    farol:"Farol (LED)", disp:"Display I2C (16×2)", enviar:"Enviar", borrar:"Borrar",
    dur:"Duración 7 s. Si el texto es largo, se trunca a 16 caracteres."
  },
  en:{
    acc:"Admin Access", ing:"Enter the PIN to continue.", entrar:"Enter",
    title:"Station — Administration", temaClaro:"Light theme", temaOscuro:"Dark theme",
    res:"Overview", buzLab:"Buzzer: ", farLab:"Beacon: ", ldr:"LDR:",
    barr:"Barriers", b1:"Barrier 1", b2:"Barrier 2", bajar:"Down", subir:"Up", auto5:"When using these controls, auto is ignored for 5 s.",
    auto:"Auto", on:"ON", off:"OFF",
    farol:"Beacon (LED)", disp:"I2C Display (16×2)", enviar:"Send", borrar:"Clear",
    dur:"Duration 7 s. Long texts are truncated to 16 chars."
  },
  pt:{
    acc:"Acesso Administradores", ing:"Digite o PIN para continuar.", entrar:"Entrar",
    title:"Estação — Administração", temaClaro:"Tema claro", temaOscuro:"Tema escuro",
    res:"Resumo", buzLab:"Buzzer: ", farLab:"Farol: ", ldr:"LDR:",
    barr:"Barreiras", b1:"Barreira 1", b2:"Barreira 2", bajar:"Baixar", subir:"Subir", auto5:"Ao usar estes controles, o automático é ignorado por 5 s.",
    auto:"Auto", on:"ON", off:"OFF",
    farol:"Farol (LED)", disp:"Display I2C (16×2)", enviar:"Enviar", borrar:"Apagar",
    dur:"Duração 7 s. Textos longos são truncados para 16 caracteres."
  }
};

function setLang(lang){
  const t = I18N[lang] || I18N.es;
  ['es','en','pt'].forEach(k=>{
    document.getElementById('b-'+k).classList.toggle('act', k===lang);
  });
  document.getElementById('t-acc').textContent = t.acc;
  document.getElementById('t-ing').textContent = t.ing;
  document.getElementById('t-entrar').textContent = t.entrar;
  document.getElementById('t-title').textContent = t.title;
  themeBtn.textContent = document.body.classList.contains('light') ? t.temaOscuro : t.temaClaro;

  document.querySelector('.card .title').textContent = t.res;
  document.getElementById('t-buz').firstChild.nodeValue = t.buzLab;
  document.getElementById('t-far').firstChild.nodeValue = t.farLab;
  document.getElementById('t-ldr').childNodes[0].nodeValue = t.ldr+" ";

  document.getElementById('t-barr').textContent = t.barr;
  document.getElementById('t-b1').textContent = t.b1;
  document.getElementById('t-b2').textContent = t.b2;
  document.getElementById('t-bajar1').textContent = t.bajar;
  document.getElementById('t-subir1').textContent = t.subir;
  document.getElementById('t-bajar2').textContent = t.bajar;
  document.getElementById('t-subir2').textContent = t.subir;
  document.getElementById('t-auto5').textContent = t.auto5;

  document.getElementById('t-auto').textContent = t.auto;
  document.getElementById('t-on').textContent = t.on;
  document.getElementById('t-off').textContent = t.off;

  document.getElementById('t-farol').textContent = t.farol;
  document.getElementById('t-auto2').textContent = t.auto;
  document.getElementById('t-on2').textContent = t.on;
  document.getElementById('t-off2').textContent = t.off;

  document.getElementById('t-disp').textContent = t.disp;
  document.getElementById('t-enviar').textContent = t.enviar;
  document.getElementById('t-borrar').textContent = t.borrar;
  document.getElementById('t-dur').textContent = t.dur;
}

// idioma por defecto
setLang('es');
</script>
</body>
</html>)HTML";
