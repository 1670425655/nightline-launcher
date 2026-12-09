/* GTA5 12.3 Launcher — rebuilt runtime prototype
 * 还原自 libgtacompat.dylib (MPLauncherViewController) + GTA5 反汇编。
 * 启动调用链见 analysis/launcher-call-chain.md。方法名尽量对齐原符号。
 */
'use strict';

/* ===================== 数据加载 ===================== */
const $ = (s, r=document) => r.querySelector(s);
const $$ = (s, r=document) => [...r.querySelectorAll(s)];

async function loadJSON(url){ const r = await fetch(url); if(!r.ok) throw new Error(url+' '+r.status); return r.json(); }

let TPL = null, I18N = null, LANG = 'zh-Hans';

function t(key){
  if(!key) return '';
  if(I18N && I18N[key] != null) return I18N[key];
  return key; // fallback: raw key
}

/* ===================== 美术占位（纯 CSS 渐变 + 首字母，代替原图） ===================== */
const ART_THEME = {
  'online-hero':['#0e5f7a','#5cd0ff'], 'online-freeroam':['#0c556b','#5cd0ff'],
  'online-host':['#0c556b','#5cd0ff'], 'online-join':['#125a7a','#7fe3c4'],
  'online-nearby':['#0c6b5e','#6ee7a8'], 'online-creator':['#4d1f8a','#b07aff'],
  'online-jobs':['#1f5a99','#4aa8ff'], 'online-heist':['#8a1f24','#ff6b6b'],
  'online-work':['#8a5a1f','#f5a623'],
  'card-franklin':['#1f7a4d','#7fe3c4'], 'card-trevor':['#9a5a12','#f5a623'],
  'card-michael':['#1f5a99','#4aa8ff'], 'card-heist':['#8a1f24','#ff6b6b'],
  'gta6-1':['#8a1f4d','#ff7ab0'], 'gta6-2':['#6a1f4d','#e05757'], 'gta6-3':['#8a3f1f','#ff9a6b'],
  'gta6-4':['#1f6a4d','#6ee7a8'], 'gta6-5':['#6a6a1f','#f0d86b'],
  'mods':['#4d1f8a','#b07aff']
};
function artBg(key){
  const [a,b] = ART_THEME[key] || ['#333','#777'];
  return `linear-gradient(135deg, ${a} 0%, ${b} 100%)`;
}
function artInitial(key){
  return (key.replace(/^(card-|gta6-|online-)/,'').slice(0,2) || '?').toUpperCase();
}
function logoDataUri(kind){
  const c = kind==='online' ? '#5cd0ff' : kind==='gta6' ? '#e05757' : '#7fe3c4';
  const svg = `<svg xmlns='http://www.w3.org/2000/svg' width='80' height='80'>
    <rect width='80' height='80' rx='18' fill='#0b0f13' stroke='${c}' stroke-opacity='.5'/>
    <text x='50%' y='54%' font-family='Arial Black' font-size='38' fill='${c}' text-anchor='middle' dominant-baseline='middle' font-weight='900'>V</text>
  </svg>`;
  return 'data:image/svg+xml;utf8,'+encodeURIComponent(svg);
}

/* ===================== 持久化（对应原版 trainer_switches.json / MACPORT_*） ===================== */
const STORE_KEY = 'gta5-launcher-v1';
function store(){ try{ return JSON.parse(localStorage.getItem(STORE_KEY))||{}; }catch(e){ return {}; } }
function saveStore(s){ localStorage.setItem(STORE_KEY, JSON.stringify(s)); }
function getEnv(name){ const s=store(); return (s.env&&s.env[name])!==undefined? s.env[name] : null; }
function setEnv(name,val){ const s=store(); s.env=s.env||{}; s.env[name]=val; saveStore(s); notifyNative('setting',{key:name,value:val}); }

/* ===================== 原生桥（iOS WKWebView，非侵入） ===================== */
// 在 iOS 包里运行时，把关键事件转发给原生 LaunchChain（MPLauncherViewController 的 message handler）。
// 浏览器环境没有 window.webkit，自动跳过，不影响 Web 原型。
function notifyNative(type, payload={}){
  try{
    const h = window.webkit && window.webkit.messageHandlers && window.webkit.messageHandlers.launcher;
    if(h) h.postMessage(Object.assign({type}, payload));
  }catch(e){ /* not in webview */ }
}

/* ===================== 启动调用链状态机 ===================== */
// 状态: boot → idle → launching → running → resuming(→ idle/running)
const STATE = { BOOT:'boot', IDLE:'idle', LAUNCHING:'launching', RUNNING:'running', RESUMING:'resuming' };

const Chain = {
  state: STATE.BOOT,
  page: 'launcher',
  chips: {},          // 每页记住的 chip (rememberChip → MACPORT_LAUNCHER_CHIP)
  selected: null,     // 选中的卡片 {mode, account, id}
  trainerToggles: 0,  // s_uToggles 位域
  mode: null,         // 'story' | 'online' | 'gta6'
  onlineChip: 'freemode',

  /* ---- 日志：还原原版输出格式 ---- */
  log(tag, msg, cls){
    const box = $('#log');
    const line = document.createElement('div'); line.className='ln';
    const time = new Date().toLocaleTimeString('zh-CN',{hour12:false});
    line.innerHTML = `<span class="t">${time}</span> <span class="${cls||tag}">[${tag}]</span> ${msg}`;
    box.appendChild(line); box.scrollTop = box.scrollHeight;
  },
  launcher(msg){ this.log('launcher', msg, 'launcher'); },
  macport(msg){ this.log('macport', msg, 'macport'); },
  err(msg){ this.log('launcher', msg, 'err'); },

  setState(s){
    this.state = s;
    const chip = $('#stateChip');
    chip.textContent = t('state.'+s) || s;
    chip.classList.toggle('live', s===STATE.RUNNING);
  },
  render(){ renderTabs(); renderPage(); },

  /* ---- 2.1 冷启动 ---- */
  async boot(){
    this.setState(STATE.BOOT);
    // bootlogo_show @0x5264
    this.macport('boot logo: launcher-logo shown');
    const bar = $('#bootBar');
    for(let i=0;i<=100;i+=8){ bar.style.width=i+'%'; await new Promise(r=>setTimeout(r,40)); }
    await this.launcherWanted();            // launcher_wanted @0xd4978
    await this.l10nLoad();                  // L10nLoad @0x717d4
    this.launcher('shown');                 // launcher_present completion @0xd5c5c
    $('#boot').classList.add('fade');
    setTimeout(()=>{ $('#boot').classList.add('hidden'); $('#app').classList.remove('hidden'); }, 500);
    this.setState(STATE.IDLE);
    this.render();
    notifyNative('ready');
  },

  // launcher_wanted(UISceneConnectionOptions) — settings.xml 一次性迁移
  async launcherWanted(){
    const tier = getEnv('MACPORT_LAUNCHER_TIER') || 'high';
    this.launcher(`settings.xml: Windowed / VSync moved to Fullscreen / Off (once)`);
    if(tier==='2gb'){
      this.launcher(`2 GB settings: Low world streaming moved to 400/96 MB (once)`);
      this.launcher(`settings.xml: DirectX moved to DirectX 10 (this GPU's argument buffers are tier 1)`);
    } else {
      this.launcher(`settings.xml: DirectX moved to DirectX 11 (once)`);
    }
    this.launcher(`settings.xml: Aspect Ratio Auto moved to 19.5:9 (once)`);
    this.launcher(`benchmark options removed from commandline.txt`);
  },

  // L10nLoad — 读 MACPORT_LAUNCHER_LANGUAGE
  async l10nLoad(){
    LANG = getEnv('MACPORT_LAUNCHER_LANGUAGE') || 'zh-Hans';
    try{ I18N = await loadJSON(`data/i18n/${LANG}.json`); }
    catch(e){ LANG='zh-Hans'; I18N = await loadJSON('data/i18n/zh-Hans.json'); }
    document.documentElement.lang = LANG;
    this.launcher(`language: ${LANG}`);     // -[MPLauncherViewController useLanguage:] @0xd1890
  },

  /* ---- 2.2 启动 ---- */
  // -[MPLauncherViewController launchWithAccount:] @0x9f0bc
  launchWithAccount(){
    const sel = this.selected;
    if(!sel){ this.err('not saved: no character picked'); return; }
    this.launcher(`continue`);
    // BLACKPORT_STORY_PROCESS — 影响 CNetwork::CheckNetworkAccess
    setEnv('BLACKPORT_STORY_PROCESS','1');
    this.macport(`launcher: story process flag set (BLACKPORT_STORY_PROCESS)`);

    if(sel.mode==='gta6'){
      this.launcher(`Grand Theft Auto VI`);
      this.gta6SetLaunch(true);
    } else {
      this.launcher(`%s`, `${sel.account} (story)`);
    }
    this.mode = sel.mode;
    this.startGameNow();
  },

  // -[MPLauncherViewController launchOnline:creator:] @0xa8ea0
  launchOnline(creator){
    const chip = this.onlineChip;
    this.launcher(`GTA Online${creator? ' (creator)':''}: ${chip}`);
    // DecideModeLocked @0x148b20 — 读 MACPORT_ONLINE
    setEnv('MACPORT_ONLINE', chip);
    this.macport(`GTA Online (local): mode = ${chip}`);
    this.mode = 'online';
    this.startGameNow();
  },

  // Gta6SetLaunch(bool) @0x9f8ac
  gta6SetLaunch(on){
    if(!on){ this.launcher(`the South Beach map removed`); return; }
    this.launcher(`GTA VI: its character cards script macport_gta6 loaded`);
    this.launcher(`GTA VI: the HUD's own character switch off (GTA6Hud.ini): Jason and Lucia`);
    this.launcher(`GTA VI: starts on the 100% save (launcher-gta6-save.sav)`);
    this.launcher(`GTA VI: map.xml written (useImportedMap true)`);   // UniversalMapLoaderApplyConfig
  },

  // StartGameNow @0x1b0370 — 拉起游戏主循环（此处为可插拔接口）
  startGameNow(){
    this.setState(STATE.LAUNCHING);
    notifyNative('start', { mode: this.mode, account: this.selected && this.selected.account });
    this.macport(`launcher: StartGameNow → _compat_RunMainEventLoop`);
    setTimeout(()=>{
      this.setState(STATE.RUNNING);
      $('#app').classList.add('hidden');
      $('#overlay').classList.remove('hidden');
      this.macport(`launcher: game running; trainer thread macport_trainer started`);
      if(this.mode==='online') this.macport(`GTA Online (local): the trainer's thread started`);
    }, 1100);
  },

  /* ---- 2.4 退出回启动器 ---- */
  // CPauseMenu::MacportReturnToLauncher @GTA5 0x1007d1dd8
  returnToLauncher(){
    notifyNative('return');
    this.macport(`Exit Game: the launcher`);
    this.macport(`launcher: %s`, `presenting MPLauncherViewController`);
    // launcher_present_resume @0xd5924
    this.launcher(`shown after Exit Game (the game waits)`);
    $('#overlay').classList.add('hidden');
    $('#app').classList.remove('hidden');
    this.setState(STATE.RESUMING);
  },
  resumeGame(){
    $('#app').classList.add('hidden');
    $('#overlay').classList.remove('hidden');
    this.setState(STATE.RUNNING);
  },

  // -[MPLauncherViewController quitTapped] @0x9d8c8
  quit(){ this.launcher(`quit`); this.setState(STATE.IDLE); },

  /* ---- 训练器 ---- */
  // _compat_TrainerToggles → MacportTrainerToggles @0x10013c8e4 (位域 s_uToggles)
  setTrainerToggle(bit, on){
    if(on) this.trainerToggles |= (1<<bit); else this.trainerToggles &= ~(1<<bit);
    const s = store(); s.trainerSwitches = this.trainerToggles; saveStore(s);
    this.macport(`trainer: switches 0x${this.trainerToggles.toString(16)}`);
    if(this.mode==='online') this.macport(`trainer: switches off in GTA Online: 0x${this.trainerToggles.toString(16)}`);
  },
  // _compat_TakeTrainerCommand → MacportTrainerCommand @0x100150934
  trainerCommand(raw){
    const cmd = (raw||'').trim();
    if(!cmd) return;
    notifyNative('command', { command: cmd });
    this.macport(`trainer: ${cmd}`);
    const [verb, ...args] = cmd.split(/\s+/);
    const v = verb.toLowerCase();
    const known = ['spawn','tp','teleport','skin','model','radio','cutscene','weapon','give','cash','god','wanted','noclip','interior','guard','emote'];
    if(known.includes(v)){
      this.macport(`trainer: ${v} ${args.join(' ')} → native dispatched`);
      if(v==='spawn') this.macport(`trainer: %d vehicles for the spawner`, 1);
    } else {
      this.macport(`trainer: unknown command %s`, cmd);  // 原日志
    }
  },
};

/* ===================== 渲染 ===================== */
function renderTabs(){
  const tabs = $('#tabs'); tabs.innerHTML='';
  TPL.pages.forEach(p=>{
    const b = document.createElement('button');
    b.className='tab'+(p.id===Chain.page?' active':'');
    b.textContent = t(p.titleKey);
    b.onclick = ()=>{ Chain.page=p.id; renderTabs(); renderPage(); };
    tabs.appendChild(b);
  });
}
function renderChips(page){
  if(!page.chips) return '';
  const cur = Chain.chips[page.id] || (page.id==='online'? Chain.onlineChip : page.chips[0].id);
  if(page.id==='online') Chain.onlineChip = cur;
  let html = `<div class="chips">`;
  page.chips.forEach(c=>{
    html += `<button class="chip${c.id===cur?' active':''}" data-chip="${c.id}">${t(c.labelKey)}</button>`;
  });
  html += `</div>`;
  return html;
}
function bindChips(page){
  $$('#stage .chip').forEach(el=>{
    el.onclick = ()=>{
      const id = el.dataset.chip;
      Chain.chips[page.id] = id;
      const s = store(); s.env = s.env||{}; s.env.MACPORT_LAUNCHER_CHIP = `${page.id}:${id}`; saveStore(s);
      if(page.id==='online') Chain.onlineChip = id;
      renderPage();
    };
  });
}
function rowControl(row){
  const val = getEnv(row.env) ?? row.default;
  if(row.control==='toggle'){
    return `<div class="toggle${val?' on':''}" data-row="${row.id}" data-bit="${row.bit??''}" data-env="${row.env||''}"></div>`;
  }
  if(row.control==='select'){
    const opts = row.options.map(o=>`<option value="${o.value}" ${o.value===val?'selected':''}>${t(o.labelKey)||o.label}</option>`).join('');
    return `<select data-row="${row.id}" data-env="${row.env||''}">${opts}</select>`;
  }
  return `<input type="${row.secure?'password':'text'}" data-row="${row.id}" data-env="${row.env||''}" value="${val??''}" placeholder="…"/>`;
}
function renderSection(sec){
  if(sec.chip && sec.chip !== RENDER_CHIP) return '';
  if(sec.type==='group'){
    return `<div class="group-title">${t(sec.titleKey)}</div>` + sec.sections.map(renderSection).join('');
  }
  if(sec.type==='hero'){
    return `<div class="hero">
      <div class="hero-art" style="background:${artBg(sec.art)}"><span class="art-initial">${artInitial(sec.art)}</span></div>
      <div class="hero-body">
        <h2 class="hero-title">${t(sec.titleKey)}</h2>
        <p class="hero-sub">${t(sec.subtitleKey)}</p>
        ${sec.goto? `<button class="btn primary" data-goto="${sec.goto}">${t(sec.actionKey)}</button>`:''}
      </div></div>`;
  }
  if(sec.type==='cards'){
    const grid = `<div class="cards" style="grid-template-columns:repeat(${sec.columns||4},1fr)">`;
    const cards = sec.cards.map(c=>`
      <div class="card mode-${c.mode}${Chain.selected&&Chain.selected.id===c.id?' selected':''}" data-card="${c.id}">
        <div class="card-art" style="background:${artBg(c.art)}"><span class="art-initial">${artInitial(c.art)}</span></div>
        <div class="card-shade"></div>
        <span class="card-badge">${c.mode==='gta6'?'GTA VI':c.mode==='story'?'STORY':'ONLINE'}</span>
        <div class="card-label">${t(c.labelKey)}</div>
        <div class="card-desc">${t(c.descKey)}</div>
      </div>`).join('');
    return grid + cards + `</div>`;
  }
  if(sec.type==='actions'){
    return `<div class="actions">` + sec.actions.map(a=>
      `<button class="btn${a.primary?' primary':''}" data-action="${a.onClick}" data-aid="${a.id}">${t(a.labelKey)}</button>`
    ).join('') + `</div>`;
  }
  if(sec.type==='settings'){
    const rows = sec.rows.filter(r=>!r.cat || r.cat===RENDER_CHIP).map(r=>`
      <div class="row">
        <div><div class="row-label">${t(r.labelKey)}</div>${r.env?`<div class="row-hint">${r.env}</div>`:''}</div>
        ${rowControl(r)}
      </div>`).join('');
    return `<div class="group-title">${t(sec.titleKey)}</div><div class="settings">${rows}</div>`;
  }
  if(sec.type==='quick'){
    return `<div class="group-title">${t(sec.titleKey)}</div>
      <div class="actions">` + sec.items.map(it=>
        `<button class="btn" data-cmd="${it.cmd}">${t(it.labelKey)}</button>`
      ).join('') + `</div>`;
  }
  if(sec.type==='command'){
    return `<div class="group-title">${t(sec.titleKey)}</div>
      <div class="command">
        <input id="cmdInput" placeholder="${t(sec.placeholderKey)}"/>
        <button class="btn primary" data-action="${sec.onClick}">${t(sec.buttonKey)}</button>
      </div>`;
  }
  return '';
}
let RENDER_CHIP = null;   // 当前页激活的 chip（用于训练器分类过滤 / 在线页内容切换）
function renderPage(){
  const page = TPL.pages.find(p=>p.id===Chain.page);
  const stage = $('#stage');
  const chipId = page.chips ? (Chain.chips[page.id] || page.chips[0].id) : null;
  RENDER_CHIP = chipId;
  if(page.id==='online' && chipId) Chain.onlineChip = chipId;
  const sections = (page.perChip && chipId && page.perChip[chipId]) || page.sections;
  let html = `<div class="page-title">${t(page.titleKey)}</div>`;
  html += renderChips(page);
  html += sections.map(renderSection).join('');
  stage.innerHTML = html;
  bindChips(page);
  bindStage(page);
}
function bindStage(page){
  // cards
  $$('#stage .card').forEach(el=>{
    el.onclick = ()=>{
      // find card def across sections
      let def=null;
      page.sections.forEach(function walk(s){
        if(s.type==='cards') s.cards.forEach(c=>{ if(c.id===el.dataset.card) def=c; });
        if(s.type==='group') s.sections.forEach(walk);
      });
      if(def){ Chain.selected = {id:def.id, mode:def.mode, account:def.account}; renderPage(); }
    };
  });
  // hero goto
  $$('#stage [data-goto]').forEach(el=>{
    el.onclick = ()=>{ Chain.page = el.dataset.goto; renderTabs(); renderPage(); };
  });
  // settings rows
  $$('#stage .toggle').forEach(el=>{
    el.onclick = ()=>{
      const on = !el.classList.contains('on');
      el.classList.toggle('on', on);
      const env = el.dataset.env, bit = el.dataset.bit;
      if(page.id==='trainer' && bit!==''){ Chain.setTrainerToggle(+bit, on); return; }
      if(env) setEnv(env, on?'1':'0');
      if(el.dataset.row==='vertical'){ $('#app').classList.toggle('vertical', on);
        Chain.launcher(`vertical mode: Aspect Ratio 19.5:9 (was Auto)`); } // ApplyVerticalShape @0xa0e94
      if(el.dataset.row==='mic') Chain.launcher(`voice chat microphone: ${on?'on':'off'}`);
    };
  });
  $$('#stage select').forEach(el=>{
    el.onchange = async ()=>{
      const env = el.dataset.env, val = el.value;
      if(env) setEnv(env, val);
      if(el.dataset.row==='language'){
        // 即时切换语言，不整页刷新
        try{ I18N = await loadJSON(`data/i18n/${val}.json`); LANG = val; }
        catch(e){ Chain.err(`language ${val}: ${e.message}`); return; }
        document.documentElement.lang = val;
        Chain.launcher(`language: ${val}`);
        $('#brandSub').textContent = TPL.app.subtitle;
        renderTabs(); renderPage();
      }
      if(el.dataset.row==='renderer') Chain.launcher(`renderer: ${val}`);
      if(el.dataset.row==='tier') Chain.launcher(`tier: ${val}`);
    };
  });
  $$('#stage input[type=text],#stage input[type=password]').forEach(el=>{
    el.onchange = ()=>{
      const env = el.dataset.env; if(env) setEnv(env, el.value);
      if(el.dataset.row==='server') Chain.launcher(`community server: ${el.value||'(none)'}`);
      if(el.dataset.row==='password') Chain.launcher(`session password: ${el.value?'set':'(none)'}`);
    };
  });
  // quick 命令按钮（训练器传送/刷车等）
  $$('#stage [data-cmd]').forEach(el=>{
    el.onclick = ()=> Chain.trainerCommand(el.dataset.cmd);
  });
  // actions
  $$('#stage [data-action]').forEach(el=>{
    el.onclick = ()=>{
      const a = el.dataset.action;
      if(a==='startGame') Chain.launchWithAccount();
      else if(a==='launchOnline') Chain.launchOnline(false);
      else if(a==='launchCreator') Chain.launchOnline(true);
      else if(a==='scanNearby') Chain.launcher(`nearby: ${Math.floor(Math.random()*3+1)} session(s) found on this Wi-Fi`);
      else if(a==='sendTrainerCommand') Chain.trainerCommand($('#cmdInput')?.value);
      else if(a==='quit') Chain.quit();
      else if(a==='importOiv') Chain.launcher(`import: OIV pack scan queued`);
      else if(a==='importSave') Chain.launcher(`save imported into Documents (${Math.floor(Math.random()*900+100)} bytes)`);
      else if(a==='importMusic') Chain.launcher(`user music: 0 imported, 0 not`);
    };
  });
  const ci = $('#cmdInput'); if(ci) ci.onkeydown = e=>{ if(e.key==='Enter'){ Chain.trainerCommand(ci.value); ci.value=''; } };
}

/* ===================== 初始化 ===================== */
function applyPersistedToggles(){
  const s = store();
  Chain.trainerToggles = s.trainerSwitches || 0;
}
(function init(){
  $('#logToggle').onclick = ()=> $('#logbar').classList.toggle('open');
  $('#btnExit').onclick = ()=> Chain.returnToLauncher();
  $('#btnResume').onclick = ()=> Chain.resumeGame();

  // PWA：注册 service worker（http/https 下生效；file:// 自动跳过）
  if('serviceWorker' in navigator && location.protocol.startsWith('http')){
    navigator.serviceWorker.register('sw.js').catch(()=>{});
  }

  (async ()=>{
    try{
      TPL = await loadJSON('data/launcher_template.json');
      applyPersistedToggles();
      // brand
      $('#brandName').textContent = TPL.app.name;
      $('#brandSub').textContent = TPL.app.subtitle;
      $('#brandLogo').style.backgroundImage = `url(${logoDataUri('main')})`;
      $('#brandLogo').style.backgroundSize='cover';
      await Chain.boot();
    }catch(e){
      console.error(e);
      $('#boot').innerHTML = `<div style="color:#ff6b6b;padding:20px">启动器加载失败：${e.message}</div>`;
    }
  })();
})();
