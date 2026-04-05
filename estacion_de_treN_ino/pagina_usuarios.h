#pragma once
const char PAGINA_USUARIOS[] PROGMEM = R"HTML(
<!doctype html>
<html lang="es">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>Estación — Usuarios</title>
<style>
  :root{
    --bg:#050817;
    --bg2:#0b1220;
    --panel:#111a2b;
    --panel-soft:#151d35;
    --txt:#eaf1ff;
    --muted:#9fb2d9;
    --acc:#2ee6a6;
    --accent2:#ffd37b;
    --border-soft:1px solid rgba(255,255,255,.06);
    --shadow-soft:0 18px 45px rgba(0,0,0,.55);
  }
  *{box-sizing:border-box}
  body{
    margin:0;
    font-family:system-ui,-apple-system,Segoe UI,Roboto,sans-serif;
    background:
      radial-gradient(circle at 0% 0%,rgba(94,234,212,.18),transparent 55%),
      radial-gradient(circle at 100% 0%,rgba(251,191,36,.18),transparent 50%),
      linear-gradient(145deg,#020617,#020617 40%,#020617 60%,#020617);
    color:var(--txt);
    min-height:100vh;
  }
  header{
    padding:14px 18px;border-bottom:1px solid rgba(148,163,184,.28);
    position:sticky;top:0;z-index:20;backdrop-filter:blur(12px);
    background:linear-gradient(120deg,rgba(15,23,42,.96),rgba(15,23,42,.9),rgba(15,23,42,.86));
    box-shadow:0 18px 40px rgba(0,0,0,.55);
  }
  .topbar{max-width:980px;margin:0 auto;display:flex;align-items:center;justify-content:space-between;gap:16px}
  .brand{display:flex;align-items:center;gap:14px}
  .brand-logo{width:52px;height:52px;border-radius:18px;object-fit:cover;box-shadow:0 10px 28px rgba(15,118,110,.75);border:1px solid rgba(148,163,184,.5);background:#020617}
  .brand-text h1{margin:0;font-size:20px;letter-spacing:.04em;font-weight:800}
  .brand-text .subtitle{margin:2px 0 0;font-size:12px;color:var(--muted)}
  .badge{font-size:11px;padding:7px 11px;border-radius:999px;border:1px solid rgba(148,163,184,.45);background:radial-gradient(circle at 0 0,rgba(34,197,161,.36),transparent 55%);display:flex;align-items:center;gap:6px;color:var(--muted);white-space:nowrap}
  .badge-dot{width:8px;height:8px;border-radius:999px;background:radial-gradient(circle at 30% 30%,#bbf7d0,#22c55e);box-shadow:0 0 12px rgba(34,197,94,.9)}
  main{max-width:900px;margin:22px auto 28px;padding:0 16px 8px;display:grid;gap:18px}
  .card{position:relative;background:radial-gradient(circle at 0 0,rgba(148,163,184,.18),transparent 55%),radial-gradient(circle at 100% 0,rgba(94,234,212,.12),transparent 55%),var(--panel);border:var(--border-soft);border-radius:18px;padding:18px 18px 16px;box-shadow:var(--shadow-soft);overflow:hidden}
  .card::before{content:"";position:absolute;inset:0;background:radial-gradient(circle at 0 0,rgba(56,189,248,.18),transparent 55%);opacity:.14;pointer-events:none}
  .card-inner{position:relative;z-index:1}
  h2{margin:0 0 8px 0;font-size:18px;letter-spacing:.03em;display:flex;align-items:center;gap:8px}
  h2 span.icon{display:inline-flex;width:24px;height:24px;align-items:center;justify-content:center;border-radius:999px;background:rgba(15,23,42,.9);border:1px solid rgba(148,163,184,.6);font-size:13px}
  p,li,small{color:var(--muted)}
  .row{display:grid;gap:10px}
  .grid2{display:grid;grid-template-columns:1fr 1fr;gap:12px}
  @media (max-width:640px){.grid2{grid-template-columns:1fr}.topbar{flex-direction:row;align-items:flex-start}}
  .btn{appearance:none;border:0;background:linear-gradient(135deg,#22c55e,#2ee6a6);color:#00211a;font-weight:700;padding:10px 14px;border-radius:12px;cursor:pointer;font-size:14px;box-shadow:0 12px 30px rgba(34,197,94,.55);display:inline-flex;align-items:center;gap:6px;transition:transform .15s ease,box-shadow .15s ease,filter .15s ease}
  .btn::after{content:"↗";font-size:11px;opacity:.85}
  .btn:hover{transform:translateY(-1px) scale(1.01);box-shadow:0 16px 40px rgba(34,197,94,.7);filter:brightness(1.02)}
  .btn.sec{background:radial-gradient(circle at 0 0,rgba(96,165,250,.35),transparent 55%),#1f2937;color:var(--txt);box-shadow:0 10px 26px rgba(15,23,42,.9)}
  .btn.sec::after{content:"";}
  input,select{width:100%;padding:10px 11px;border-radius:10px;border:1px solid rgba(148,163,184,.45);background:radial-gradient(circle at 0 0,rgba(15,23,42,.9),rgba(15,23,42,.98));color:var(--txt);font-size:14px;outline:none;transition:border-color .15s ease,box-shadow .15s ease,background .15s ease}
  input:focus,select:focus{border-color:#2ee6a6;box-shadow:0 0 0 1px rgba(45,212,191,.7)}
  .pill{display:inline-flex;align-items:center;gap:6px;background:rgba(15,23,42,.98);border:1px solid rgba(148,163,184,.7);padding:6px 11px;border-radius:999px;font-size:12px;margin-right:6px;box-shadow:0 10px 24px rgba(15,23,42,.9)}
  .pill-dot{width:7px;height:7px;border-radius:999px;background:radial-gradient(circle at 30% 30%,#fde68a,#facc15)}
  .big{font-size:28px;font-weight:800}
  .muted{color:var(--muted)}
  .ok{color:#2ee6a6}
  .warn{color:#ffb84d}
  ul{padding-left:18px;margin:0} ul li{margin-bottom:4px}
  .tarifas-grid{display:grid;grid-template-columns:repeat(auto-fit,minmax(180px,1fr));gap:12px;margin-top:10px}
  .tarjeta-tarifa{padding:10px 12px;border-radius:14px;background:radial-gradient(circle at 0 0,rgba(56,189,248,.18),transparent 55%),var(--panel-soft);border:1px solid rgba(148,163,184,.4);box-shadow:0 10px 28px rgba(15,23,42,.9)}
  .tarifa-label{font-size:11px;text-transform:uppercase;letter-spacing:.08em;color:var(--muted)}
  .tarifa-monto{font-size:26px;font-weight:800;margin-top:4px}
  .hint{font-size:11px;color:var(--muted);margin-top:6px}
  .card-badge{position:absolute;top:12px;right:14px;font-size:11px;padding:4px 8px;border-radius:999px;background:rgba(15,23,42,.96);border:1px solid rgba(148,163,184,.4);color:var(--muted)}
  .lang{display:flex;gap:8px;align-items:center}
  .lang button{appearance:none;border:1px solid rgba(148,163,184,.45);background:#0f172a;color:var(--txt);padding:6px 10px;border-radius:10px;cursor:pointer;font-size:12px}
  .lang .act{border-color:#2ee6a6}
</style>
</head>
<body>
<header>
  <div class="topbar">
    <div class="brand">
      <img src="https://i.postimg.cc/rspB7YvN/smart-rail.jpg" alt="SmartRail" class="brand-logo">
      <div class="brand-text">
        <h1 id="t-title">Estación — Información para pasajeros</h1>
        <p class="subtitle" id="t-sub">Tarifas, horarios y ayuda rápida para tu viaje.</p>
      </div>
    </div>
    <div class="lang">
      <span class="badge"><span class="badge-dot"></span><span id="t-online">Sistema SmartRail • Online</span></span>
      <button id="b-es" class="act" onclick="setLang('es')">ES</button>
      <button id="b-en" onclick="setLang('en')">EN (UK)</button>
      <button id="b-pt" onclick="setLang('pt')">PT</button>
    </div>
  </div>
</header>

<main>
  <!-- Tarifas -->
  <section class="card">
    <div class="card-inner">
      <div class="card-badge" id="t-badge-tarifas">Tarifas oficiales</div>
      <h2><span class="icon">💳</span><span id="t-tarifas">Tarifas</span></h2>
      <p id="t-tarifas-desc">Valores vigentes para el servicio de la estación.</p>
      <div class="tarifas-grid">
        <div class="tarjeta-tarifa">
          <div class="tarifa-label" id="t-estudiantes">Estudiantes</div>
          <div class="tarifa-monto">$0,50</div>
          <div class="hint" id="t-cred">Presentando credencial estudiantil vigente.</div>
        </div>
        <div class="tarjeta-tarifa">
          <div class="tarifa-label" id="t-general">General</div>
          <div class="tarifa-monto">$250</div>
          <div class="hint" id="t-no-bonif">Tarifa estándar para pasajeros no bonificados.</div>
        </div>
      </div>
      <small class="hint" id="t-dni">Recordá llevar tu DNI y credencial en los controles.</small>
    </div>
  </section>

  <!-- Google Maps -->
  <section class="card">
    <div class="card-inner">
      <div class="card-badge" id="t-badge-maps">Cómo llegar</div>
      <h2><span class="icon">📍</span><span id="t-ubic">Ubicación</span></h2>
      <p id="t-maps-desc">Consultá recorridos, combinaciones y tiempos estimados de viaje con Google Maps.</p>
      <button class="btn" id="t-btn-maps" onclick="window.open('https://maps.google.com','_blank')">Abrir en Google Maps</button>
    </div>
  </section>

  <!-- Frecuencias -->
  <section class="card">
    <div class="card-inner">
      <div class="card-badge" id="t-badge-servicio">Servicio</div>
      <h2><span class="icon">⏱️</span><span id="t-freq">Frecuencias</span></h2>
      <div class="row">
        <div class="grid2">
          <div>
            <label id="t-modo-dia">Modo de día</label>
            <select id="modo" onchange="refreshFrecuencia()">
              <option value="10" id="opt-lv">Lunes a Viernes (cada 10 min)</option>
              <option value="20" id="opt-s">Sábados (cada 20 min)</option>
              <option value="30" id="opt-df">Domingos y Feriados (cada 30 min)</option>
            </select>
          </div>
          <div>
            <label id="t-freq-actual">Frecuencia actual</label>
            <div id="freqLbl" class="pill">
              <span class="pill-dot"></span>
              10 min
            </div>
          </div>
        </div>
        <ul id="lista" style="margin:0 0 6px 4px"></ul>
        <small class="hint" id="t-hor-est">Horarios estimados. Sujetos a operación y estado del servicio.</small>
      </div>
    </div>
  </section>

  <!-- Próximo tren (sin RTC) -->
  <section class="card">
    <div class="card-inner">
      <div class="card-badge" id="t-badge-calc">Cálculo rápido</div>
      <h2><span class="icon">🚆</span><span id="t-calc-title">¿En cuánto pasa el próximo tren?</span></h2>
      <div class="grid2">
        <div>
          <label id="t-hora-act">Hora actual (HH:MM)</label>
          <input id="hora" placeholder="Ej: 14:37" maxlength="5" oninput="validaHora(this)">
        </div>
        <div class="row">
          <label>&nbsp;</label>
          <button class="btn sec" id="t-btn-hdis" onclick="ponerHoraDispositivo()">Usar hora del dispositivo</button>
        </div>
      </div>
      <div class="row" style="margin-top:10px">
        <button class="btn" id="t-btn-calc" onclick="calcular()">Calcular próximo tren</button>
        <div id="resultado" class="muted"></div>
      </div>
    </div>
  </section>
</main>

<script>
  // ====== Frecuencia + lista de salidas ======
  function refreshFrecuencia(){
    const f = parseInt(document.getElementById('modo').value,10);
    document.getElementById('freqLbl').innerHTML = '<span class="pill-dot"></span> ' + f + ' min';
    const lista = document.getElementById('lista'); lista.innerHTML = '';
    const now = new Date();
    const base = new Date(
      now.getFullYear(), now.getMonth(), now.getDate(),
      now.getHours(), Math.ceil(now.getMinutes()/f)*f, 0
    );
    for(let i=0;i<6;i++){
      const t = new Date(base.getTime()+i*f*60000);
      const li = document.createElement('li');
      li.textContent = t.toTimeString().slice(0,5) + ' hs';
      lista.appendChild(li);
    }
  }

  // ====== Input HH:MM ======
  function validaHora(inp){
    let v = inp.value.replace(/[^0-9:]/g,'').slice(0,5);
    if(v.length === 2 && !v.includes(':')) v = v + ':';
    inp.value = v;
  }

  // ====== Hora del dispositivo ======
  function ponerHoraDispositivo(){
    const d = new Date();
    const hh = ('0'+d.getHours()).slice(-2);
    const mm = ('0'+d.getMinutes()).slice(-2);
    document.getElementById('hora').value = `${hh}:${mm}`;
  }

  // ====== Cálculo próximo tren ======
  function calcular(){
    const f = parseInt(document.getElementById('modo').value,10);
    const v = document.getElementById('hora').value.trim();
    const out = document.getElementById('resultado');
    const m = /^([0-1]?\d|2[0-3]):([0-5]\d)$/.exec(v);
    if(!m){
      out.innerHTML = '<span class="warn">Ingresá una hora válida HH:MM</span>';
      return;
    }
    const hh = parseInt(m[1],10), mm = parseInt(m[2],10);
    const total = hh*60 + mm;
    const resto = total % f;
    const faltan = (resto===0) ? 0 : (f - resto);
    const proximo = (total + faltan) % 1440;
    const prHH = ('0'+Math.floor(proximo/60)).slice(-2);
    const prMM = ('0'+(proximo%60)).slice(-2);
    out.innerHTML = `Próximo tren a las <b>${prHH}:${prMM}</b>. <span class="ok">Pasa en ${faltan} min</span>.`;
  }

  // ====== I18N ======
  const I18N = {
    es:{
      title:"Estación — Información para pasajeros",
      sub:"Tarifas, horarios y ayuda rápida para tu viaje.",
      online:"Sistema SmartRail • Online",
      badgeTar:"Tarifas oficiales", tarifas:"Tarifas",
      tarifasDesc:"Valores vigentes para el servicio de la estación.",
      estudiantes:"Estudiantes", cred:"Presentando credencial estudiantil vigente.",
      general:"General", nobonif:"Tarifa estándar para pasajeros no bonificados.",
      dni:"Recordá llevar tu DNI y credencial en los controles.",
      badgeMaps:"Cómo llegar", ubic:"Ubicación",
      mapsDesc:"Consultá recorridos, combinaciones y tiempos estimados de viaje con Google Maps.",
      btnMaps:"Abrir en Google Maps",
      badgeSrv:"Servicio", freq:"Frecuencias",
      modoDia:"Modo de día", freqAct:"Frecuencia actual",
      optLV:"Lunes a Viernes (cada 10 min)", optS:"Sábados (cada 20 min)", optDF:"Domingos y Feriados (cada 30 min)",
      horEst:"Horarios estimados. Sujetos a operación y estado del servicio.",
      badgeCalc:"Cálculo rápido", calcTitle:"¿En cuánto pasa el próximo tren?",
      horaAct:"Hora actual (HH:MM)", btnHdis:"Usar hora del dispositivo",
      btnCalc:"Calcular próximo tren"
    },
    en:{
      title:"Station — Passenger information",
      sub:"Fares, timetables and quick help for your journey.",
      online:"SmartRail System • Online",
      badgeTar:"Official fares", tarifas:"Fares",
      tarifasDesc:"Current values for the station service.",
      estudiantes:"Students", cred:"Show a valid student ID.",
      general:"General", nobonif:"Standard fare for non-discounted passengers.",
      dni:"Carry your ID and credential at controls.",
      badgeMaps:"How to get there", ubic:"Location",
      mapsDesc:"Check routes, connections and estimated travel times with Google Maps.",
      btnMaps:"Open in Google Maps",
      badgeSrv:"Service", freq:"Frequencies",
      modoDia:"Day mode", freqAct:"Current frequency",
      optLV:"Mon–Fri (every 10 min)", optS:"Saturdays (every 20 min)", optDF:"Sundays & Holidays (every 30 min)",
      horEst:"Estimated times. Subject to operation and service status.",
      badgeCalc:"Quick calculator", calcTitle:"When does the next train depart?",
      horaAct:"Current time (HH:MM)", btnHdis:"Use device time",
      btnCalc:"Calculate next train"
    },
    pt:{
      title:"Estação — Informações ao passageiro",
      sub:"Tarifas, horários e ajuda rápida para sua viagem.",
      online:"Sistema SmartRail • Online",
      badgeTar:"Tarifas oficiais", tarifas:"Tarifas",
      tarifasDesc:"Valores vigentes para o serviço da estação.",
      estudiantes:"Estudantes", cred:"Apresentando carteira de estudante válida.",
      general:"Geral", nobonif:"Tarifa padrão para passageiros sem desconto.",
      dni:"Leve seu documento e credencial nos controles.",
      badgeMaps:"Como chegar", ubic:"Localização",
      mapsDesc:"Consulte rotas, integrações e tempos estimados no Google Maps.",
      btnMaps:"Abrir no Google Maps",
      badgeSrv:"Serviço", freq:"Frequências",
      modoDia:"Modo do dia", freqAct:"Frequência atual",
      optLV:"Seg–Sex (a cada 10 min)", optS:"Sábados (a cada 20 min)", optDF:"Domingos e Feriados (a cada 30 min)",
      horEst:"Horários estimados. Sujeitos à operação.",
      badgeCalc:"Cálculo rápido", calcTitle:"Em quanto passa o próximo trem?",
      horaAct:"Hora atual (HH:MM)", btnHdis:"Usar hora do dispositivo",
      btnCalc:"Calcular próximo trem"
    }
  };

  function setLang(lang){
    const t = I18N[lang] || I18N.es;
    ['es','en','pt'].forEach(k=>{
      document.getElementById('b-'+k).classList.toggle('act', k===lang);
    });
    document.getElementById('t-title').textContent = t.title;
    document.getElementById('t-sub').textContent = t.sub;
    document.getElementById('t-online').textContent = t.online;

    document.getElementById('t-badge-tarifas').textContent = t.badgeTar;
    document.getElementById('t-tarifas').textContent = t.tarifas;
    document.getElementById('t-tarifas-desc').textContent = t.tarifasDesc;
    document.getElementById('t-estudiantes').textContent = t.estudiantes;
    document.getElementById('t-cred').textContent = t.cred;
    document.getElementById('t-general').textContent = t.general;
    document.getElementById('t-no-bonif').textContent = t.nobonif;
    document.getElementById('t-dni').textContent = t.dni;

    document.getElementById('t-badge-maps').textContent = t.badgeMaps;
    document.getElementById('t-ubic').textContent = t.ubic;
    document.getElementById('t-maps-desc').textContent = t.mapsDesc;
    document.getElementById('t-btn-maps').textContent = t.btnMaps;

    document.getElementById('t-badge-servicio').textContent = t.badgeSrv;
    document.getElementById('t-freq').textContent = t.freq;
    document.getElementById('t-modo-dia').textContent = t.modoDia;
    document.getElementById('t-freq-actual').textContent = t.freqAct;
    document.getElementById('opt-lv').textContent = t.optLV;
    document.getElementById('opt-s').textContent = t.optS;
    document.getElementById('opt-df').textContent = t.optDF;
    document.getElementById('t-hor-est').textContent = t.horEst;

    document.getElementById('t-badge-calc').textContent = t.badgeCalc;
    document.getElementById('t-calc-title').textContent = t.calcTitle;
    document.getElementById('t-hora-act').textContent = t.horaAct;
    document.getElementById('t-btn-hdis').textContent = t.btnHdis;
    document.getElementById('t-btn-calc').textContent = t.btnCalc;

    refreshFrecuencia();
  }

  // init
  refreshFrecuencia();
  setLang('es');
</script>
</body>
</html>
)HTML";
