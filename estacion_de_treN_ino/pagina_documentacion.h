#pragma once
 
const char PAGINA_DOC[] PROGMEM = R"HTML(
<!DOCTYPE html>
<html lang="es">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1.0">
<title>Paso a paso del proyecto</title>
<style>
  body {
    margin: 0;
    font-family: "Segoe UI", Roboto, system-ui, sans-serif;
    background: linear-gradient(145deg, #0b1220, #111b33);
    color: #eaf1ff;
  }
 
  header {
    background-color: rgba(255, 255, 255, 0.05);
    display: flex;
    align-items: center;
    justify-content: center;
    gap: 20px;
    padding: 15px 0;
    border-bottom: 1px solid rgba(255,255,255,0.1);
    backdrop-filter: blur(6px);
    position: relative;
  }
 
  /* Logo */
  .logo {
    position: absolute;
    left: 20px;
    top: 10px;
  }
 
  .logo img {
    height: 50px;
    width: auto;
    border-radius: 10px;
  }
 
  header button {
    background: none;
    border: 2px solid transparent;
    color: #eaf1ff;
    font-size: 1rem;
    font-weight: 600;
    padding: 10px 20px;
    border-radius: 10px;
    cursor: pointer;
    transition: 0.3s;
  }
 
  header button:hover {
    border-color: #8ee6c6;
    color: #8ee6c6;
  }
 
  header button.active {
    background-color: #8ee6c6;
    color: #0b1220;
  }
 
  main {
    padding: 40px 20px;
    max-width: 1100px;
    margin: auto;
  }
 
  h1 {
    text-align: center;
    color: #8ee6c6;
    text-shadow: 0 0 10px rgba(142, 230, 198, 0.4);
    margin-bottom: 30px;
  }
 
  p {
    line-height: 1.7;
    text-align: justify;
    font-size: 1rem;
    margin-bottom: 20px;
  }
 
  .video-list {
    display: grid;
    grid-template-columns: repeat(auto-fit, minmax(320px, 1fr));
    gap: 25px;
  }
 
  .card {
    background: rgba(255, 255, 255, 0.04);
    border: 1px solid rgba(255, 255, 255, 0.08);
    border-radius: 16px;
    padding: 25px 20px;
    box-shadow: 0 8px 20px rgba(0,0,0,0.25);
    transition: 0.3s;
    text-align: center;
  }
 
  .card:hover {
    transform: translateY(-6px);
    border-color: #8ee6c6;
  }
 
  .card img {
    width: 100%;
    height: 180px;
    object-fit: cover;
    border-radius: 12px;
    margin-bottom: 15px;
    cursor: pointer;
    transition: transform 0.3s;
  }
 
  .card img:hover {
    transform: scale(1.03);
  }
 
  .card h3 {
    color: #ffd37b;
    margin-bottom: 12px;
  }
 
  a.btn {
    display: inline-block;
    text-align: center;
    text-decoration: none;
    color: #0b1220;
    background-color: #8ee6c6;
    font-weight: 600;
    padding: 10px 18px;
    border-radius: 10px;
    transition: background 0.3s, transform 0.3s;
  }
 
  a.btn:hover {
    background-color: #ffd37b;
    transform: scale(1.05);
  }
 
  section {
    display: none;
  }
 
  section.active {
    display: block;
  }
 
  iframe {
    width: 100%;
    height: 80vh;
    border: none;
    border-radius: 12px;
    box-shadow: 0 0 20px rgba(0,0,0,0.4);
  }
 
  footer {
    text-align: center;
    margin-top: 60px;
    font-size: 0.9rem;
    color: #ccc;
  }
</style>
</head>
<body>
 
<header>
  <!-- Logo de la empresa -->
  <div class="logo">
    <img src="https://i.postimg.cc/rspB7YvN/smart-rail.jpg" alt="Logo de la empresa">
  </div>
 
  <button class="tab-button active" data-section="quienes">Quiénes somos</button>
  <button class="tab-button" data-section="videos">Paso a paso del proyecto</button>
  <button class="tab-button" data-section="explicacion">Explicación de los videos</button>
  <button class="tab-button" data-section="gantt">Carta Gantt</button>
  <button class="tab-button" data-section="bitacora">Bitácora</button>
</header>
 
<main>
  <!-- Sección Quiénes somos -->
  <section id="quienes" class="active">
    <h1>Quiénes somos</h1>
    <iframe src="https://docs.google.com/document/d/e/2PACX-1vRtoWQW_oh4unUhwYEqG7nQ8CCnk_2uPtKx806l46UdYaERGARFZ6qdWZRCio9hR3GlEFvF2JEzSY1v/pub?embedded=true"></iframe>
  </section>
 
  <!-- Sección Paso a paso del proyecto -->
  <section id="videos">
    <h1>Paso a paso del proyecto</h1>
 
    <div class="video-list">
 
      <div class="card">
        <a href="https://youtube.com/shorts/WGEWQ1Pjl3c?feature=share" target="_blank">
          <img src="https://i.postimg.cc/zX20BQKM/rueba-de-sensor-infrarrojo-de-proximidad.jpg" alt="Portada Video 1">
        </a>
        <h3>Video 1 - PRUEBA DE SENSOR INFRARROJO (IR) DE PROXIMIDAD</h3>
        <a href="https://youtube.com/shorts/WGEWQ1Pjl3c?feature=share" target="_blank" class="btn">Ver en YouTube</a>
      </div>
 
      <div class="card">
        <a href="https://youtu.be/Up4vooCkZ7I" target="_blank">
          <img src="https://i.postimg.cc/NMsn3H1g/Aplicacion-de-termocontractil-con-encendedor.jpg" alt="Portada Video 2">
        </a>
        <h3>Video 2 - APLICACIÓN DE TERMOCONTRAÍBLE CON ENCENDEDOR</h3>
        <a href="https://youtu.be/Up4vooCkZ7I" target="_blank" class="btn">Ver en YouTube</a>
      </div>
 
      <div class="card">
        <a href="https://youtube.com/shorts/KjK7GOKKtbA?feature=share" target="_blank">
          <img src="https://i.postimg.cc/tgvPbsf7/INTERFAZ-WEB-DE-CONTROL-REMOTO-PANEL-DE-EMPLEADOS.jpg" alt="Portada Video 3">
        </a>
        <h3>Video 3 - INTERFAZ WEB DE CONTROL REMOTO - PANEL DE EMPLEADOS</h3>
        <a href="https://youtube.com/shorts/KjK7GOKKtbA?feature=share" target="_blank" class="btn">Ver en YouTube</a>
      </div>
 
      <div class="card">
        <a href="https://youtube.com/shorts/zTIKzqAlEiQ" target="_blank">
          <img src="https://i.postimg.cc/j5JGQ7Y6/SISTEMA-COMPLETO-DE-MONITOREO-DE-LUMINOSIDAD-CON-DASHBOARD-WEB.jpg" alt="Portada Video 4">
        </a>
        <h3>Video 4 - SISTEMA COMPLETO DE MONITOREO DE LUMINOSIDAD CON DASHBOARD WEB</h3>
        <a href="https://youtube.com/shorts/zTIKzqAlEiQ" target="_blank" class="btn">Ver en YouTube</a>
      </div>
 
      <div class="card">
        <a href="https://youtube.com/shorts/5EuV7RYysn8?feature=share" target="_blank">
          <img src="https://i.postimg.cc/mDQmgNGj/bvdbhsdnzdb.jpg" alt="Portada Video 5">
        </a>
        <h3>Video 5 - CONTROL MANUAL REMOTO DE BUZZER Y SERVOMOTORES VÍA APLICACIÓN MÓVIL</h3>
        <a href="https://youtube.com/shorts/50I703C8xWg?feature=share" target="_blank" class="btn">Ver en YouTube</a>
      </div>
 
      <div class="card">
        <a href="https://youtube.com/shorts/Pi0I66-kxbc?feature=share" target="_blank">
          <img src="https://i.postimg.cc/bv0nG6sj/urheughfhg.jpg" alt="Portada Video 6">
        </a>
        <h3>Video 6 - PRUEBA COMPLETA DE SISTEMA INTEGRADO: DETECCIÓN AUTOMÁTICA + MONITOREO + CONTROL MANUAL</h3>
        <a href="https://youtube.com/shorts/Pi0I66-kxbc?feature=share" target="_blank" class="btn">Ver en YouTube</a>
      </div>
 
      <div class="card">
        <a href="https://youtube.com/shorts/5kCQNHPXMUQ?feature=share" target="_blank">
          <img src="https://i.postimg.cc/MpmRHPcZ/egndgrtjhfbgrtjf.jpg" alt="Portada Video 7">
        </a>
        <h3>Video 7 - PRUEBA DE SENSOR LDR (FOTORESISTOR) Y CONTROL DE LED</h3>
        <a href="https://youtube.com/shorts/5kCQNHPXMUQ?feature=share" target="_blank" class="btn">Ver en YouTube</a>
      </div>
 
      <div class="card">
        <a href="https://youtube.com/shorts/xKHkmTDsKI4?feature=share" target="_blank">
          <img src="https://i.postimg.cc/j5pCZPWG/fdnghjrtdfhv.jpg" alt="Portada Video 8">
        </a>
        <h3>Video 8 - PRUEBA DE PANTALLA LCD 16x2 CON MENSAJE DE ALERTA</h3>
        <a href="https://youtube.com/shorts/xKHkmTDsKI4?feature=share" target="_blank" class="btn">Ver en YouTube</a>
      </div>
 
      <div class="card">
        <a href="https://youtube.com/shorts/c4Ns30bAPBA?feature=share" target="_blank">
          <img src="https://i.postimg.cc/8kwz72wD/dfjgjkvrdfhcvuserjd.jpg" alt="Portada Video 9">
        </a>
        <h3>Video 9 - MONITOREO REMOTO DE SENSOR LDR CON INTERFAZ WEB</h3>
        <a href="https://youtube.com/shorts/c4Ns30bAPBA?feature=share" target="_blank" class="btn">Ver en YouTube</a>
      </div>
 
      <div class="card">
        <a href="https://youtu.be/RtnxHOi62fA" target="_blank">
          <img src="https://i.postimg.cc/RZtmLy1H/hdxbvhdfcxbv.jpg" alt="Portada Video 10">
        </a>
        <h3>Video 10 - PREPARACIÓN DE MULTICONDUCTOR - TRENZADO DE CABLES</h3>
        <a href="https://youtu.be/RtnxHOi62fA" target="_blank" class="btn">Ver en YouTube</a>
      </div>
 
      <div class="card">
        <a href="https://youtu.be/2OXAUS3gFxc" target="_blank">
          <img src="https://i.postimg.cc/BQHsxRB4/fdbjhvhfbgv.jpg" alt="Portada Video 11">
        </a>
        <h3>Video 11 - PROCESO DE SOLDADURA DE MULTICONDUCTOR</h3>
        <a href="https://youtu.be/2OXAUS3gFxc" target="_blank" class="btn">Ver en YouTube</a>
      </div>
 
    </div>
  </section>
 
  <!-- Sección Explicación de los videos -->
  <section id="explicacion">
    <h1>Explicación de los videos</h1>
    <iframe src="https://docs.google.com/document/d/e/2PACX-1vRx-_kSYUF08oa5XD3nZ0eA3GwKlsDvdbZ0ZVKCrCjkEl34m8ej0SFNQTvqhqkBaA/pub?embedded=true"></iframe>
  </section>

  <!-- Sección Carta Gantt -->
  <section id="gantt">
    <h1>Carta Gantt</h1>
    <!-- Cambiá este enlace por el de tu Gantt publicado -->
    <iframe src="https://docs.google.com/spreadsheets/d/e/2PACX-1vTfHZTVNK2AIdmwiG_PWigoZEbUZmDLRauqvFmULA3wEVkvAXIBvXBNBvLJ80X0AYwOktPKheM17Vae/pubhtml?gid=1984327866&single=true"></iframe>
  </section>

  <!-- Sección Bitácora -->
  <section id="bitacora">
    <h1>Bitácora</h1>
    <!-- Cambiá este enlace por el de tu bitácora publicada -->
    <iframe src="https://docs.google.com/spreadsheets/d/e/2PACX-1vTfHZTVNK2AIdmwiG_PWigoZEbUZmDLRauqvFmULA3wEVkvAXIBvXBNBvLJ80X0AYwOktPKheM17Vae/pubhtml?gid=917261484&single=true"></iframe>
  </section>
</main>
 
<footer>
  &copy; 2025 Proyecto SmartRail - Todos los derechos reservados.
</footer>
 
<script>
  const buttons = document.querySelectorAll(".tab-button");
  const sections = document.querySelectorAll("section");
 
  buttons.forEach(btn => {
    btn.addEventListener("click", () => {
      buttons.forEach(b => b.classList.remove("active"));
      btn.classList.add("active");
      const sectionId = btn.getAttribute("data-section");
      sections.forEach(sec => sec.classList.remove("active"));
      document.getElementById(sectionId).classList.add("active");
    });
  });
</script>
 
</body>
</html>
)HTML";