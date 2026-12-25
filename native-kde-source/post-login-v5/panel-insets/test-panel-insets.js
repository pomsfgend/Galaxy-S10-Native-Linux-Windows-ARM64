const fs=require('fs'),vm=require('vm'),assert=require('assert');
const apply=fs.readFileSync(__dirname+'/apply-panel-insets.js','utf8'), rollback=fs.readFileSync(__dirname+'/rollback-panel-insets.js','utf8');
function fixture(w,h) {
 const b={id:1,location:'bottom',screen:0,widgetIds:[5,9,10],alignment:'left',offset:0,lengthMode:'fill',length:w,minimumLength:200,maximumLength:w};
 const items=[b], logs=[];
 const ctx=vm.createContext({screenCount:1,panels:()=>items.slice(),screenGeometry:()=>({width:w,height:h}),Panel:function(){Object.assign(this,{id:2,screen:0,location:'floating',widgetIds:[],remove:()=>items.splice(items.indexOf(this),1)});items.push(this);},panelById:id=>items.find(x=>x.id===id),print:s=>logs.push(s)});
 return {b,items,logs,ctx};
}
for(const [w,h] of [[640,1351],[1351,640],[800,1689],[1689,800]]){
 const f=fixture(w,h), old=JSON.stringify(f.b);const rec=vm.runInContext(apply,f.ctx);
 assert.equal(f.items.length,2);assert.equal(f.items[1].height,48);assert.equal(f.items[1].hiding,'none');assert.equal(f.items[1].location,'top');assert.equal(f.items[1].lengthMode,'fill');
 assert.equal(f.b.alignment,'center');assert.equal(f.b.length,Math.min(w,h)-96);assert((w-f.b.length)/2>=48);assert((h-f.b.length)/2>=48);
 assert.deepEqual(f.b.widgetIds,[5,9,10]);assert.throws(()=>vm.runInContext(apply,f.ctx));
 f.ctx.receipt=rec;vm.runInContext(rollback+'\nrollbackS10PanelInsets(receipt);',f.ctx);assert.equal(f.items.length,1);assert.equal(JSON.stringify(f.b),old);
}
const bad=fixture(500,1000);assert.throws(()=>vm.runInContext(apply,bad.ctx));assert.equal(bad.items.length,1);
const multi=fixture(640,1351);multi.ctx.screenCount=2;assert.throws(()=>vm.runInContext(apply,multi.ctx));assert.equal(multi.items.length,1);
console.log('PASS 4 geometry/rollback fixtures, duplicate/multiscreen/size refusal; actual Plasma layout untested');
