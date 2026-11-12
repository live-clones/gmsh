// The assistant of the ONELAB web app: a model of a provider (OpenAI for
// now), asked from the page with the user's own key. The key is kept here, in
// memory (gone with the page), and in the storage of the browser only if the
// user asks for it; it is sent only to the provider, in the header of its
// requests: never to Gmsh (its options, the script, the ONELAB database), to
// the solver's worker, or to the messages.

const providers = {
  openai: {name: 'OpenAI', models: 'https://api.openai.com/v1/models',
           responses: 'https://api.openai.com/v1/responses'},
};

// what the browser keeps (the key only if asked)
const stored = {provider: 'assistantProvider', model: 'assistantModel',
                key: 'assistantKey'};
const load = (name) => { try { return localStorage.getItem(name); } catch(e) { return null; } };
const save = (name, value) => {
  try {
    if(value) localStorage.setItem(name, value);
    else localStorage.removeItem(name);
  } catch(e) {}
};

let provider = load(stored.provider) || 'openai';
let model = load(stored.model) || '';
let key = load(stored.key) || '';

// The error of the answer r of a provider (its message if it gives one)
function failure(name, r, body) {
  const why = (body && body.error && body.error.message) || r.statusText;
  if(r.status === 401) return `Key refused by ${providers[name].name}: ${why}`;
  return `${providers[name].name} answered ${r.status}: ${why}`;
}

// The models of a provider the key gives, sorted: {models} or {error}
async function listModels(name, k) {
  let r;
  try {
    r = await fetch(providers[name].models, {headers: {Authorization: 'Bearer ' + k}});
  }
  catch(e) {
    return {error: `No answer from ${providers[name].name} (network?)`};
  }
  let body = null;
  try { body = await r.json(); } catch(e) {}
  if(!r.ok) return {error: failure(name, r, body)};
  const models = ((body && body.data) || []).map((m) => m.id).sort();
  return {models};
}

// The dialog of the key (see #keyDialog in onelab.html), shown by show()
export function installKeyDialog(setStatus) {
  const $ = (id) => document.getElementById(id);
  const dialog = $('keyDialog'), text = $('keyText'), remember = $('keyRemember'),
        models = $('keyModel'), note = $('keyStatus'), select = $('keyProvider');
  for(const [name, p] of Object.entries(providers))
    select.add(new Option(p.name, name));
  const tell = (t, error = false) => {
    note.textContent = t;
    note.classList.toggle('error', error);
  };
  // the models in the list, the one chosen kept if it is there
  const fill = (list, chosen) => {
    models.replaceChildren(...list.map((m) => new Option(m, m)));
    if(chosen && !list.includes(chosen)) models.add(new Option(chosen, chosen), 0);
    models.value = chosen || list[0] || '';
  };
  $('keyTest').addEventListener('click', async () => {
    const k = text.value.trim();
    if(!k) return tell('No key to test', true);
    tell('Asking ' + providers[select.value].name + '...');
    const r = await listModels(select.value, k);
    if(r.error) return tell(r.error, true);
    fill(r.models, models.value);
    tell(`Key accepted: ${r.models.length} models`);
  });
  $('keyForget').addEventListener('click', () => {
    key = '';
    save(stored.key, '');
    text.value = '';
    remember.checked = false;
    tell('Key forgotten');
    setStatus('Assistant key forgotten');
  });
  dialog.addEventListener('close', () => {
    if(dialog.returnValue !== 'save') return;
    provider = select.value;
    model = models.value;
    key = text.value.trim();
    save(stored.provider, provider);
    save(stored.model, model);
    save(stored.key, remember.checked ? key : '');
    setStatus(key ? `Assistant key set (${providers[provider].name}` +
              (model ? ', ' + model : '') + (remember.checked ? ', remembered' : '') + ')' :
              'No assistant key');
  });
  return function show() {
    select.value = provider;
    text.value = key;
    remember.checked = !!load(stored.key);
    fill(model ? [model] : [], model);
    tell('');
    dialog.showModal();
  };
}

// The panel of the assistant (see #assistantTab in onelab.html): the
// conversation, which Gmsh keeps, with its tools (see Assistant.h), lib its
// module; the page sends the requests, with the key, which Gmsh never gets.
// page: {prepare(call): before a call that may change the model, why it is
// refused ('' if it is not), changed(changes): after such calls, run(name,
// arguments): a call the page runs itself (the source of Gmsh), its result}.
// keyDialog shows the dialog of the key
export function installAssistant(lib, page, keyDialog) {
  const $ = (id) => document.getElementById(id);
  const list = $('assistantMessages'), input = $('assistantInput'),
        send = $('assistantSend');
  const gmsh = (name, types, args) => JSON.parse(lib.ccall(name, 'string', types, args));
  // the request under way
  let controller = null;
  // a message of the conversation (kind: user, assistant, tool, tool failed,
  // note or error), its text never read as HTML
  const show = (kind, text, code = '') => {
    const d = document.createElement('div');
    d.className = 'msg ' + kind;
    d.textContent = text;
    if(code) {
      const pre = document.createElement('pre');
      pre.textContent = code;
      d.append(pre);
    }
    list.append(d);
    list.scrollTop = list.scrollHeight;
  };
  const shown = (r) => { for(const m of r.shown) show(m.kind, m.text, m.code); };
  // an answer of the model to the conversation so far: {status, body}
  async function respond(signal) {
    const body = lib.ccall('gmshWebAssistantRequest', 'string', ['string', 'string'],
                           [provider, model]);
    let r;
    try {
      r = await fetch(providers[provider].responses, {
        method: 'POST', signal, body,
        headers: {'Content-Type': 'application/json', Authorization: 'Bearer ' + key},
      });
    }
    catch(e) {
      if(e.name === 'AbortError') throw e;
      throw new Error(`No answer from ${providers[provider].name} (network?)`);
    }
    return {status: r.status, body: await r.text()};
  }
  async function ask(text) {
    if(!key || !model) {
      keyDialog();
      return;
    }
    shown(gmsh('gmshWebAssistantAsk', ['string'], [text]));
    controller = new AbortController();
    const signal = controller.signal;
    send.textContent = 'Stop';
    try {
      for(;;) {
        const {status, body} = await respond(signal);
        const answer = gmsh('gmshWebAssistantAnswer', ['number', 'string'], [status, body]);
        shown(answer);
        let modified = false, changes = 0;
        for(const call of answer.calls) {
          if(call.here) {
            const refused = call.modifies ? await page.prepare(call) : '';
            const r = gmsh('gmshWebAssistantRun', ['string', 'string'], [call.id, refused]);
            if(call.modifies && !refused) {
              modified = true;
              changes |= r.changes;
            }
            shown(r);
            continue;
          }
          let result;
          try { result = await page.run(call.name, JSON.parse(call.arguments)); }
          catch(e) { result = {error: e.message}; }
          shown(gmsh('gmshWebAssistantOutput', ['string', 'string'],
                     [call.id, JSON.stringify(result)]));
        }
        if(modified) page.changed(changes);
        if(!answer.more || signal.aborted) break;
      }
    }
    catch(e) {
      if(e.name !== 'AbortError') show('error', e.message);
    }
    if(signal.aborted) show('note', 'Stopped');
    controller = null;
    send.textContent = 'Send';
  }
  const go = () => {
    if(controller) {
      controller.abort();
      return;
    }
    const text = input.value.trim();
    if(!text) return;
    input.value = '';
    ask(text);
  };
  send.addEventListener('click', go);
  input.addEventListener('keydown', (e) => {
    if(e.key === 'Enter' && !e.shiftKey) {
      e.preventDefault();
      go();
    }
  });
  $('assistantNew').addEventListener('click', () => {
    if(controller) controller.abort();
    lib.ccall('gmshWebAssistantClear', null, [], []);
    list.replaceChildren();
  });
  $('assistantKey').addEventListener('click', () => keyDialog());
}
