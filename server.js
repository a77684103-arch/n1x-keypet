import express from 'express';
import fs from 'fs';
import crypto from 'crypto';
import path from 'path';
import { fileURLToPath } from 'url';

const __filename = fileURLToPath(import.meta.url);
const __dirname = path.dirname(__filename);

const app = express();
const PORT = process.env.PORT || 3000;

app.use(express.json({ limit: '15mb' }));

// Disable caching for root, simulator, and firmware files
app.use((req, res, next) => {
  const p = req.path || req.url.split('?')[0];
  if (p === '/' || p.endsWith('/') || p.endsWith('.wasm') || p.endsWith('.js') || p.endsWith('.html')) {
    res.setHeader('Cache-Control', 'no-store, no-cache, must-revalidate');
    res.setHeader('Pragma', 'no-cache');
  }
  next();
});

function buildStandaloneSimOsHtml(snapshot) {
  const simPath = path.join(__dirname, 'sim', 'web', 'index.html');
  let html = fs.readFileSync(simPath, 'utf8');
  const payload = snapshot && typeof snapshot === 'object' ? snapshot : {};
  const storageObj = payload.storage && typeof payload.storage === 'object' ? payload.storage : {};
  const runtimeObj = payload.runtime && typeof payload.runtime === 'object' ? payload.runtime : {};
  const cleanStorage = {};
  for (const [k, v] of Object.entries(storageObj)) {
    if (typeof k === 'string' && k.startsWith('keypet.') && v !== null && v !== undefined) {
      cleanStorage[k] = String(v);
    }
  }
  const seedHash = crypto
    .createHash('sha1')
    .update(JSON.stringify({ storage: cleanStorage, runtime: runtimeObj, t: payload.exportedAt || '' }))
    .digest('hex')
    .slice(0, 12);
  const safeJson = JSON.stringify({
    seedId: `__n1x_export_seed_${seedHash}`,
    exportedAt: payload.exportedAt || new Date().toISOString(),
    storage: cleanStorage,
    runtime: runtimeObj
  }).replace(/</g, '\\u003c');

  const injectScript =
`<script>
(function(){
  window.__N1X_STANDALONE_EXPORT__ = true;
  var boot = ${safeJson};
  window.__N1X_EXPORT_META__ = boot;
  try {
    if (!localStorage.getItem(boot.seedId)) {
      var st = boot.storage || {};
      Object.keys(st).forEach(function(k){
        if (k.indexOf('keypet.') === 0 && st[k] !== null && st[k] !== undefined) {
          localStorage.setItem(k, String(st[k]));
        }
      });
      localStorage.setItem(boot.seedId, '1');
    }
  } catch (e) {}
})();
</script>
`;
  const anchor = '<script type="importmap">';
  if (html.includes(anchor)) {
    html = html.replace(anchor, injectScript + anchor);
  } else {
    html = html.replace('</body>', injectScript + '</body>');
  }
  return html;
}

app.get('/api/export-sim-os', (req, res) => {
  try {
    const html = buildStandaloneSimOsHtml(null);
    const dateTag = new Date().toISOString().slice(0, 10);
    res.setHeader('Content-Type', 'text/html; charset=utf-8');
    res.setHeader('Content-Disposition', `attachment; filename="n1x-os-3d-${dateTag}.html"`);
    res.send(html);
  } catch (err) {
    res.status(500).json({ error: 'Failed to export 3D simulator OS' });
  }
});

app.post('/api/export-sim-os', (req, res) => {
  try {
    const html = buildStandaloneSimOsHtml(req.body);
    const dateTag = new Date().toISOString().slice(0, 10);
    res.setHeader('Content-Type', 'text/html; charset=utf-8');
    res.setHeader('Content-Disposition', `attachment; filename="n1x-os-3d-${dateTag}.html"`);
    res.send(html);
  } catch (err) {
    res.status(500).json({ error: 'Failed to export 3D simulator OS' });
  }
});

// Serve docs/ at root
app.use(express.static(path.join(__dirname, 'docs')));

// Serve sim/web at /simulator and /sim
app.use('/simulator', express.static(path.join(__dirname, 'sim', 'web')));
app.use('/sim', express.static(path.join(__dirname, 'sim', 'web')));

// Serve root assets and public directory (favicon.ico, etc.)
app.use('/assets', express.static(path.join(__dirname, 'assets')));
app.use(express.static(path.join(__dirname, 'public')));

app.listen(PORT, '0.0.0.0', () => {
  console.log(`Pip KeyPet server running on http://0.0.0.0:${PORT}`);
});
