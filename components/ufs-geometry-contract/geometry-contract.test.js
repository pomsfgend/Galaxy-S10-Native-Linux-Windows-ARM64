const results = (()=>{
// Pure offline geometry contract; no device access or writes.
const MAX64=(1n<<64n)-1n;
const guid=x=>typeof x==='string' && /^[0-9a-f]{8}-(?:[0-9a-f]{4}-){3}[0-9a-f]{12}$/i.test(x);
function geometry(m, target) {
 if(!guid(m.diskGuid)||!guid(target.diskGuid)||m.diskGuid.toLowerCase()!==target.diskGuid.toLowerCase())throw Error('disk identity');
 if(!guid(target.partitionGuid))throw Error('target identity');
 if(![512n,4096n].includes(m.logicalBlockBytes)||m.logicalBlockBytes!==target.logicalBlockBytes)throw Error('logical sector');
 const s=m.logicalBlockBytes,c=m.capacityBytes;
 if(typeof c!=='bigint'||c<=0n||c>MAX64||c%s)throw Error('capacity');
 if(m.primaryCRCValid!==true||m.backupCRCValid!==true||m.entryCRCValid!==true||m.primaryBackupEqual!==true)throw Error('GPT evidence');
 const n=c/s;
 if(typeof m.firstUsableLBA!=='bigint'||typeof m.lastUsableLBA!=='bigint'||m.firstUsableLBA<2n||m.lastUsableLBA<m.firstUsableLBA||m.lastUsableLBA>=n-1n)throw Error('usable range');
 if(!Array.isArray(m.partitions)||!m.partitions.length)throw Error('partition list');
 const seen=new Set(),arr=[];
 for(const p of m.partitions){
   if(!guid(p.guid)||seen.has(p.guid.toLowerCase()))throw Error('partition identity');
   seen.add(p.guid.toLowerCase());
   if(typeof p.first!=='bigint'||typeof p.last!=='bigint'||p.first<m.firstUsableLBA||p.last<p.first||p.last>m.lastUsableLBA)throw Error('partition range');
   arr.push(p);
 }
 arr.sort((a,b)=>a.first<b.first?-1:a.first>b.first?1:0);
 if(arr.some((p,i)=>i>0&&p.first<=arr[i-1].last))throw Error('partition overlap');
 const p=arr.find(x=>x.guid.toLowerCase()===target.partitionGuid.toLowerCase());
 if(!p)throw Error('missing target');
 const start=p.first*s,length=(p.last-p.first+1n)*s,end=start+length;
 if(length<=0n||end>c||end>MAX64)throw Error('byte range');
 if(target.expectedBytes!==undefined&&length!==target.expectedBytes)throw Error('expected size');
 return {start,length,endExclusive:end};
}
const g='11111111-aaaa-4444-8888-222222222222',p='33333333-bbbb-4444-8888-444444444444',other='11111111-2222-3333-4444-555555555555';
const m={diskGuid:g,logicalBlockBytes:4096n,capacityBytes:127943049216n,primaryCRCValid:true,backupCRCValid:true,entryCRCValid:true,primaryBackupEqual:true,firstUsableLBA:6n,lastUsableLBA:31236090n,partitions:[{guid:p,number:39,first:5986560n,last:30400511n}]};
const t={diskGuid:g,partitionGuid:p,logicalBlockBytes:4096n,expectedBytes:99999547392n};
const results=[];
function test(name,pass,fn){try{let v=fn();results.push({name,pass:pass===true,actual:Object.fromEntries(Object.entries(v).map(([k,v])=>[k,String(v)]))});}catch(e){results.push({name,pass:pass===false,error:e.message});}}
test('observed numeric geometry; synthetic GUIDs and GPT proof flags',true,()=>geometry(m,t));
test('same GUID renumbered',true,()=>geometry({...m,partitions:[{...m.partitions[0],number:77}]},t));
test('wrong logical size',false,()=>geometry({...m,logicalBlockBytes:512n},t));
test('wrong disk GUID',false,()=>geometry({...m,diskGuid:other},t));
test('backup GPT invalid',false,()=>geometry({...m,backupCRCValid:false},t));
test('table CRC invalid',false,()=>geometry({...m,entryCRCValid:false},t));
test('GPT pair mismatch',false,()=>geometry({...m,primaryBackupEqual:false},t));
test('target missing',false,()=>geometry({...m,partitions:[{...m.partitions[0],guid:other}]},t));
test('duplicate target GUID',false,()=>geometry({...m,partitions:[...m.partitions,{guid:p,first:100n,last:200n}]},t));
test('overlap',false,()=>geometry({...m,partitions:[...m.partitions,{guid:other,first:30000000n,last:31000000n}]},t));
test('adjacent partition',true,()=>geometry({...m,partitions:[...m.partitions,{guid:other,first:30400512n,last:30400600n}]},t));
test('reversed interval',false,()=>geometry({...m,partitions:[{...m.partitions[0],first:30400512n}]},t));
test('outside disk',false,()=>geometry({...m,partitions:[{...m.partitions[0],last:31236096n}]},t));
test('wrong size',false,()=>geometry({...m,partitions:[{...m.partitions[0],last:30400510n}]},t));
test('fractional capacity',false,()=>geometry({...m,capacityBytes:127943049217n},t));
test('64-bit overflow capacity',false,()=>geometry({...m,capacityBytes:1n<<64n},t));
return results;
})();
console.log(JSON.stringify({pass:results.filter(x=>x.pass).length,total:results.length,results},null,2));
if(results.some(x=>!x.pass))process.exitCode=1;
