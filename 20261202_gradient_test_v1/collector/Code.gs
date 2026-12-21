// 스프레드시트에 연결한 Apps Script에 붙여 넣고 아래 주소를 실제 GitHub Pages origin으로 바꿉니다.
const ALLOWED_ORIGIN = 'https://YOUR-USERNAME.github.io';
const VERSION = 'CP-gradient-1.0';
const ANSWER = ["schema_version", "session_id", "participant", "session_started_utc", "session_completed_utc", "time_zone", "utc_offset_min", "random_seed", "question", "axis", "preset_id", "trial_started_utc", "submitted_utc", "trial_wall_ms", "range_start", "range_end", "step", "chip_id", "initial_position", "h_deg", "s_pct", "l_pct", "correct_rank", "response_rank", "rank_error", "absolute_rank_error", "correct_position", "play_count", "trial_exact_count", "trial_inversions", "trial_spearman_rho", "trial_pair_accuracy"];
const EVENT = ["schema_version", "session_id", "participant", "session_started_utc", "session_completed_utc", "time_zone", "utc_offset_min", "random_seed", "event_index", "at_utc", "since_start_ms", "phase", "question", "axis", "preset_id", "tutorial_step", "event", "chip_id", "from_position", "to_position", "board_after", "h_deg", "s_pct", "l_pct", "input_method"];
const LEDGER = ['session_id','status','answer_start','answer_count','event_start','event_count','received_utc'];
const TABS = {answers:'CP_answers_v1', events:'CP_events_v1', ledger:'CP_sessions_v1'};

function setupCollector(){
  if(!/^https:\/\/[A-Za-z0-9.-]+(?::\d+)?$/.test(ALLOWED_ORIGIN)||ALLOWED_ORIGIN.includes('YOUR-USERNAME'))throw new Error('ALLOWED_ORIGIN에 실제 https 주소를 지정하세요. 마지막 슬래시나 경로를 넣지 않습니다.');
  const book=SpreadsheetApp.getActiveSpreadsheet();
  if(!book)throw new Error('수집용 스프레드시트에서 이 스크립트를 열어 주세요.');
  PropertiesService.getScriptProperties().setProperty('CP_BOOK', book.getId());
  ensureSheet_(book,TABS.answers,ANSWER);ensureSheet_(book,TABS.events,EVENT);ensureSheet_(book,TABS.ledger,LEDGER);
}
function ensureSheet_(book,name,cols){
  const sheet=book.getSheetByName(name)||book.insertSheet(name);
  if(sheet.getMaxColumns()<cols.length)sheet.insertColumnsAfter(sheet.getMaxColumns(),cols.length-sheet.getMaxColumns());
  if(sheet.getLastRow()===0){sheet.getRange(1,1,1,cols.length).setValues([cols]);sheet.setFrozenRows(1);}
  else if(JSON.stringify(sheet.getRange(1,1,1,cols.length).getValues()[0])!==JSON.stringify(cols))throw new Error('시트 머리글 불일치');
  return sheet;
}
function safeRow_(row){return row.map(v=>typeof v==='string'&&/^[\s\uFEFF]*[=+@-]/.test(v)?"'"+v:v);}
function validate_(p){
  if(!p||p.version!==VERSION||!/^[a-f0-9]{32}$/.test(p.id)||!Array.isArray(p.answers)||p.answers.length!==90||!Array.isArray(p.events)||p.events.length<1||p.events.length>15000)throw new Error('형식');
  const first=p.answers[0];
  if(!Array.isArray(first)||typeof first[2]!=='string'||!first[2].trim()||first[2].length>80||!Number.isFinite(Date.parse(first[3]))||!Number.isFinite(Date.parse(first[4])))throw new Error('참가 정보');
  const meta=JSON.stringify(first.slice(0,8));
  for(const [rows,cols] of [[p.answers,ANSWER],[p.events,EVENT]])for(const r of rows){
    if(!Array.isArray(r)||r.length!==cols.length||r[0]!==VERSION||r[1]!==p.id||JSON.stringify(r.slice(0,8))!==meta||r.some(x=>typeof x!=='number'&&typeof x!=='string'||typeof x==='number'&&!Number.isFinite(x)||typeof x==='string'&&x.length>512))throw new Error('행 데이터');
  }
  for(let q=1;q<=9;q++){
    const rows=p.answers.filter(r=>r[8]===q);
    if(rows.length!==10||!['H','S','L'].includes(rows[0][9])||new Set(rows.map(r=>r[10])).size!==1)throw new Error('문항 데이터');
    for(const col of ['correct_rank','response_rank']){
      const ranks=rows.map(r=>r[ANSWER.indexOf(col)]).sort((a,b)=>a-b);
      if(ranks.some((v,i)=>v!==i+1))throw new Error('순위');
    }
  }
}
function writeRows_(sheet,start,rows,width){
  const required=start+rows.length-1;
  if(required>sheet.getMaxRows())sheet.insertRowsAfter(sheet.getMaxRows(),required-sheet.getMaxRows());
  for(let i=0;i<rows.length;i+=400){
    const chunk=rows.slice(i,i+400).map(safeRow_);
    const range=sheet.getRange(start+i,1,chunk.length,width);
    range.setValues(chunk);
  }
}
function store_(p){
  const bookId=PropertiesService.getScriptProperties().getProperty('CP_BOOK');
  if(!bookId)throw new Error('초기 설정 필요');
  const lock=LockService.getScriptLock();lock.waitLock(20000);
  try{
    const book=SpreadsheetApp.openById(bookId);
    const ans=ensureSheet_(book,TABS.answers,ANSWER),events=ensureSheet_(book,TABS.events,EVENT),ledger=ensureSheet_(book,TABS.ledger,LEDGER);
    const nr=ledger.getLastRow()-1;
    const known=nr?ledger.getRange(2,1,nr,7).getValues():[];
    const prev=known.findIndex(r=>r[0]===p.id);
    let row,record;
    if(prev>=0){
      row=prev+2;record=known[prev];
      if(record[3]!==p.answers.length||record[5]!==p.events.length)throw new Error('동일 ID 데이터 불일치');
      if(record[1]==='saved')return;
    }else{
      const nextStart=(sheet,at)=>known.reduce((m,r)=>Math.max(m,Number(r[at])+Number(r[at+1])),sheet.getLastRow()+1);
      row=ledger.getLastRow()+1;
      record=[p.id,'pending',nextStart(ans,2),p.answers.length,nextStart(events,4),p.events.length,new Date().toISOString()];
      writeRows_(ledger,row,[record],7);SpreadsheetApp.flush();
    }
    writeRows_(ans,record[2],p.answers,ANSWER.length);writeRows_(events,record[4],p.events,EVENT.length);
    SpreadsheetApp.flush();ledger.getRange(row,2).setValue('saved');SpreadsheetApp.flush();
  }finally{lock.releaseLock();}
}
function doPost(e){
  const args=e&&e.parameter||{};
  if(args.origin!==ALLOWED_ORIGIN||!/^[a-f0-9]{32}$/.test(args.nonce||''))return HtmlService.createHtmlOutput('요청 형식을 확인해 주세요.');
  let id='',ok=false;
  try{
    if(!args.payload||args.payload.length>4000000)throw new Error('크기');
    const p=JSON.parse(args.payload);if(/^[a-f0-9]{32}$/.test(p.id))id=p.id;
    validate_(p);store_(p);ok=true;
  }catch(err){console.warn('Color Pipette submission failed: '+err.message);}
  const receipt=JSON.stringify({kind:'cp-gradient-receipt',nonce:args.nonce,id,ok}).replace(/</g,'\\u003c');
  return HtmlService.createHtmlOutput('<!doctype html><meta charset="utf-8"><script>window.top.postMessage('+receipt+','+JSON.stringify(ALLOWED_ORIGIN)+');</script>').setXFrameOptionsMode(HtmlService.XFrameOptionsMode.ALLOWALL);
}
