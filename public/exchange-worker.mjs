import createExchange from './exchange-safe.mjs';

self.onmessage = async ({ data }) => {
  try {
    let input = Array.from(new TextEncoder().encode(data + '\n'));
    let output = '';
    const append = line => { output += line + '\n'; };
    const app = await createExchange({
      stdin: () => input.length ? input.shift() : null,
      print: append,
      printErr: append,
    });
    app.FS.writeFile('/Rates.txt', '01.01.2026 20.00 18.00 0.20 0.45 4.00\n');
    app.FS.writeFile('/Transactions.txt', '1 01.01.2026 EUR 100.00\n');
    app.callMain([]);
    let report = '';
    try { report = app.FS.readFile('/Profit.txt', { encoding: 'utf8' }); } catch {}
    self.postMessage({ output, report });
  } catch (error) {
    self.postMessage({ error: String(error) });
  }
};
