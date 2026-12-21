// Google Apps Script. Keep credentials in Project Settings > Script properties.
const ALLOWED_ORIGIN = 'https://2jinw00.github.io';
const VERSION='CP-gradient-2.0';
const FIELDS=["row_type", "participant", "question", "axis", "chip_id", "correct_order", "response_order", "correct_rank", "response_rank", "absolute_rank_error", "exact_chips", "wall_s", "visible_s", "silent_visible_s_est", "first_place_visible_s", "last_edit_to_submit_visible_s", "plays", "replays", "first_placements", "repositions", "returns", "reinsertions", "preset_id", "question_count", "visibility_quality", "trial_pair_accuracy", "trial_spearman_rho", "phase", "event", "at_utc", "from_position", "to_position", "board_after", "schema_version", "session_id", "session_started_utc", "session_completed_utc", "time_zone", "utc_offset_min", "random_seed", "trial_started_utc", "submitted_utc", "trial_wall_ms", "range_start", "range_end", "step", "initial_position", "h_deg", "s_pct", "l_pct", "rank_error", "correct_position", "play_count", "trial_exact_count", "trial_inversions", "event_index", "since_start_ms", "tutorial_step", "input_method", "practice_correct_order", "practice_correct_rank"];
const TAB='CP_unified_v2', LOG='CP_receipts_v2';
const LEDGER=['session_id','state','start_row','row_count','csv_sha256'];
function mode_(){const m=PropertiesService.getScriptProperties().getProperty('MODE')||'sheet';if(!['sheet','github','both'].includes(m))throw Error('MODE');return m;}
function setupCollector(){
  const mode=mode_();
  if(mode!=='github'){
    const book=SpreadsheetApp.getActiveSpreadsheet();
    if(!book)throw Error('수집용 스프레드시트에서 실행하세요.');
    PropertiesService.getScriptProperties().setProperty('CP_BOOK',book.getId());
    ensure_(book,TAB,FIELDS);ensure_(book,LOG,LEDGER);
  }
  if(mode!=='sheet')checkRepo_();
}
function ensure_(book,name,headers){
  const t=book.getSheetByName(name)||book.insertSheet(name);
  if(t.getMaxColumns()<headers.length)t.insertColumnsAfter(t.getMaxColumns(),headers.length-t.getMaxColumns());
  if(!t.getLastRow()){t.getRange(1,1,1,headers.length).setValues([headers]);t.setFrozenRows(1);}
  else if(JSON.stringify(t.getRange(1,1,1,headers.length).getValues()[0])!==JSON.stringify(headers))throw Error('시트 머리글 불일치');
  return t;
}
function literal_(v){return typeof v==='string'&&/^[\s\uFEFF]*[=+@-]/.test(v)?"'"+v:v;}
function csv_(rows){return '\uFEFF'+[FIELDS,...rows].map(row=>row.map(v=>'"'+String(literal_(v)).replace(/"/g,'""')+'"').join(',')).join('\r\n')+'\r\n';}
function validate_(p){
  if(!p||p.version!==VERSION||!(/^[a-f0-9]{32}$/).test(p.id)||![3,6,9,12,15].includes(p.count)||!Array.isArray(p.rows)||p.rows.length>16000)throw Error('응답 형식');
  const col=k=>FIELDS.indexOf(k);
  const t=[],c=[],ev=[];
  for(const r of p.rows){
    if(!Array.isArray(r)||r.length!==FIELDS.length||r[col('session_id')]!==p.id||r[col('schema_version')]!==VERSION||r[col('question_count')]!==p.count||
      r.some(x=>!(typeof x==='string'&&x.length<=512||typeof x==='number'&&Number.isFinite(x))))throw Error('행 형식');
    const name=r[col('participant')];if(typeof name!=='string'||name.length>80||!name.trim())throw Error('참가 정보');
    const key=r[col('row_type')];if(key==='trial')t.push(r);else if(key==='chip')c.push(r);else if(key==='event')ev.push(r);else throw Error('행 종류');
  }
  if(t.length!==p.count||c.length!==p.count*10||!ev.length)throw Error('응답 행 수');
  const axes={H:0,S:0,L:0};
  for(let q=1;q<=p.count;q++){
    const trial=t.filter(r=>r[col('question')]===q),chips=c.filter(r=>r[col('question')]===q);
    if(trial.length!==1||chips.length!==10)throw Error('문항 구성');
    const axis=trial[0][col('axis')];if(!Object.prototype.hasOwnProperty.call(axes,axis))throw Error('축');axes[axis]++;
    for(const key of ['correct_rank','response_rank']){
      const ranks=chips.map(r=>r[col(key)]).sort((a,b)=>a-b);
      if(ranks.some((v,i)=>v!==i+1))throw Error('순위 값');
    }
  }
  if(Object.values(axes).some(n=>n!==p.count/3))throw Error('축별 문항 수');
}
function writeRows_(t,start,rows){
  const required=start+rows.length-1;
  if(t.getMaxRows()<required)t.insertRowsAfter(t.getMaxRows(),required-t.getMaxRows());
  for(let i=0;i<rows.length;i+=250){
    const chunk=rows.slice(i,i+250).map(r=>r.map(literal_));
    t.getRange(start+i,1,chunk.length,chunk[0].length).setValues(chunk);
  }
}
function gh_(path,method,body){
  const sp=PropertiesService.getScriptProperties(),repo=sp.getProperty('GITHUB_REPO')||'',token=sp.getProperty('GITHUB_TOKEN');
  if(!/^[a-zA-Z0-9][a-zA-Z0-9-]*\/[a-zA-Z0-9][a-zA-Z0-9._-]*$/.test(repo)||!token)throw Error('GitHub 속성 설정 필요');
  const opts={method,headers:{Authorization:'Bearer '+token,Accept:'application/vnd.github+json','X-GitHub-Api-Version':'2022-11-28'},muteHttpExceptions:true,followRedirects:false};
  if(body){opts.contentType='application/json';opts.payload=JSON.stringify(body);}
  return UrlFetchApp.fetch('https://api.github.com/repos/'+repo+path,opts);
}
function checkRepo_(){
  const resp=gh_('','get');
  if(resp.getResponseCode()!==200||JSON.parse(resp.getContentText()).private!==true)throw Error('비공개 저장소 설정을 확인하세요.');
}
function hex_(bytes){return bytes.map(v=>(v&255).toString(16).padStart(2,'0')).join('');}
function gitStore_(p,bytes){
  checkRepo_();
  const path='/contents/results/'+p.id+'.csv';
  const response=gh_(path,'put',{message:'Save Color Pipette session '+p.id.slice(0,12),content:Utilities.base64Encode(bytes)});
  const status=response.getResponseCode();
  if(status===201)return;
  if(status===422||status===409){
    const existing=gh_(path,'get');
    const hash=hex_(Utilities.computeDigest(Utilities.DigestAlgorithm.SHA_1,Utilities.newBlob('blob '+bytes.length+'\u0000').getBytes().concat(bytes)));
    if(existing.getResponseCode()===200&&JSON.parse(existing.getContentText()).sha===hash)return;
  }
  throw Error('GitHub 저장 확인 실패 ('+status+')');
}
function sheetStore_(p,digest){
  const book=SpreadsheetApp.openById(PropertiesService.getScriptProperties().getProperty('CP_BOOK'));
  const t=ensure_(book,TAB,FIELDS),ledger=ensure_(book,LOG,LEDGER);
  const n=ledger.getLastRow()-1,known=n?ledger.getRange(2,1,n,LEDGER.length).getValues():[];
  const i=known.findIndex(r=>r[0]===p.id);
  let start,line;
  if(i>=0){
    const prior=known[i];if(prior[3]!==p.rows.length||prior[4]!==digest)throw Error('세션 자료 불일치');
    if(prior[1]==='saved')return;start=prior[2];line=i+2;
  }else{
    start=known.reduce((k,r)=>Math.max(k,Number(r[2])+Number(r[3])),t.getLastRow()+1);line=ledger.getLastRow()+1;
    writeRows_(ledger,line,[[p.id,'pending',start,p.rows.length,digest]]);SpreadsheetApp.flush();
  }
  writeRows_(t,start,p.rows);SpreadsheetApp.flush();ledger.getRange(line,2).setValue('saved');SpreadsheetApp.flush();
}
function store_(p){
  const lock=LockService.getScriptLock();lock.waitLock(20000);
  try{
    const mode=mode_(),bytes=Utilities.newBlob(csv_(p.rows),'text/csv').getBytes();
    if(mode!=='github')sheetStore_(p,hex_(Utilities.computeDigest(Utilities.DigestAlgorithm.SHA_256,bytes)));
    if(mode!=='sheet')gitStore_(p,bytes);
  }finally{lock.releaseLock();}
}
function doPost(e){
  const a=e&&e.parameter||{};
  if(a.origin!==ALLOWED_ORIGIN||!/^[a-f0-9]{32}$/.test(a.nonce||''))return HtmlService.createHtmlOutput('요청 형식을 확인하세요.');
  let id='',ok=false;
  try{
    if(!a.payload||a.payload.length>6000000)throw Error('요청 크기');
    const p=JSON.parse(a.payload);if(/^[a-f0-9]{32}$/.test(p.id))id=p.id;
    validate_(p);store_(p);ok=true;
  }catch(err){console.warn('Color Pipette: '+err.message);}
  const msg=JSON.stringify({kind:'cp-gradient-receipt',nonce:a.nonce,id,ok}).replace(/</g,'\\u003c');
  return HtmlService.createHtmlOutput('<!doctype html><meta charset="utf-8"><script>window.top.postMessage('+msg+','+JSON.stringify(ALLOWED_ORIGIN)+');</script>').setXFrameOptionsMode(HtmlService.XFrameOptionsMode.ALLOWALL);
}
