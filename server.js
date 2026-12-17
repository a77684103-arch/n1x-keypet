import express from 'express';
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
