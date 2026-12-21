/** Browser Web Serial. Expects one newline-terminated JSON object per measurement.
 * {"type":"rgbsample","seq":1,"ms":1234,"r":100,"g":100,"b":100,"c":100}
 */
export class SerialSensor {
  constructor(onData,onState=()=>{}){this.onData=onData;this.onState=onState;this.port=null;this.reader=null;this.alive=false;}
  async connect(){
    if(!('serial' in navigator))throw Error('이 브라우저는 Web Serial을 지원하지 않습니다. Chrome/Edge의 localhost 또는 HTTPS를 사용하세요.');
    this.port=await navigator.serial.requestPort();
    await this.port.open({baudRate:115200});
    this.alive=true;this.onState('connected');
    this.loopPromise=this.loop().catch(err=>this.onState(`error: ${err.message}`));
  }
  async loop(){
    const decoder=new TextDecoder();let carry='';
    while(this.alive && this.port?.readable){
      this.reader=this.port.readable.getReader();
      try{
        while(this.alive){
          const {value,done}=await this.reader.read();if(done)break;
          carry+=decoder.decode(value,{stream:true});
          if(carry.length>8192)carry=carry.slice(-4096);
          let cut;
          while((cut=carry.indexOf('\n'))>=0){
            const line=carry.slice(0,cut).trim();carry=carry.slice(cut+1);
            if(!line.startsWith('{'))continue;
            try {const frame=JSON.parse(line);
              if(frame.type==='rgbsample' && ['r','g','b','c'].every(k=>Number.isFinite(frame[k])))this.onData(frame);
            }catch(_) {/* skip malformed lines */}
          }
        }
      }finally{this.reader.releaseLock();this.reader=null;}
    }
  }
  async disconnect(){
    this.alive=false;
    if(this.reader)await this.reader.cancel();
    if(this.loopPromise)await this.loopPromise;
    if(this.port){await this.port.close();this.port=null;}
    this.onState('disconnected');
  }
}
