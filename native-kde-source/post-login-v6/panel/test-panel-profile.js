const fs=require('fs'),vm=require('vm'),assert=require('assert');
const code=fs.readFileSync(require('path').join(__dirname,'panel-profile-candidate.js'),'utf8');
const old=[23,24,25,26,27,37,38], types=['org.kde.plasma.kickoff','org.kde.plasma.pager','org.kde.plasma.icontasks','org.kde.plasma.marginsseparator','org.kde.plasma.systemtray','org.kde.plasma.digitalclock','org.kde.plasma.showdesktop'], spacer='org.kde.plasma.panelspacer';
function mock(W,H,unexpected=false){
  let order=old.slice(),m=new Map(),seq=44,printed=[];
  const pane={id:22,screen:0,location:'bottom',height:46,hiding:'none',alignment:'center',offset:0,floating:true,opacity:'adaptive',lengthMode:'fill',widgetById:id=>m.get(id),widgets:()=>order.map(id=>m.get(id)),addWidget(type){let w=widget(seq++,type);order.push(w.id);m.set(w.id,w);return w;}};
  for(const key of ['length','minimumLength','maximumLength'])Object.defineProperty(pane,key,{get(){return W},set(){throw Error('forbidden width mutation')}});
  function widget(id,type){const c={};return {id,type,currentConfigGroup:[],geometry:{x:0,y:0,width:1,height:48},get configKeys(){return Object.keys(c)},get index(){return order.indexOf(id)},set index(i){order=order.filter(x=>x!==id);order.splice(Math.min(Math.max(0,i),order.length-1),0,id)},readConfig(k,d){return Object.hasOwn(c,k)?c[k]:d},writeConfig(k,v){c[k]=v},reloadConfig(){},remove(){order=order.filter(x=>x!==id);m.delete(id)}}}
  for(let i=0;i<old.length;i++)m.set(old[i],widget(old[i],types[i]));
  if(unexpected){order.push(99);m.set(99,widget(99,'unrelated'));}
  const ctx=vm.createContext({panels:()=>[pane],screenCount:1,screenGeometry:()=>({width:W,height:H}),knownWidgetTypes:[spacer],print:s=>printed.push(s)});
  vm.runInContext(code,ctx);return {ctx,pane,m,order:()=>order.slice(),printed};
}
const expected={1:['bottom',46,24,24],2:['bottom',92,24,68],4:['top',46,24,24],8:['top',92,68,24]};
for(const rot of [1,2,4,8]){
  const portrait=rot===1||rot===4;const W=portrait?640:1351,H=portrait?1351:640;
  const x=mock(W,H);x.ctx.rotation=rot;
  assert.equal(vm.runInContext('preflightS10PanelProfile(rotation).preflightPass',x.ctx),true); const r=vm.runInContext('prepareS10PanelProfile(rotation)',x.ctx);x.ctx.r=r;
  assert.equal(x.pane.location,'bottom');vm.runInContext('commitS10PanelProfile(r,rotation)',x.ctx);
  const [edge,height,left,right]=expected[rot];assert.equal(x.pane.location,edge);assert.equal(x.pane.height,height);
  assert.equal(x.pane.lengthMode,'fill');assert.deepStrictEqual(x.order().filter(i=>old.includes(i)),old);
  assert.equal(x.order().length,11);assert.equal(x.m.get(r.created[0]).readConfig('length',0),left);assert.equal(x.m.get(r.created[3]).readConfig('length',0),right);
  let center=(left+W-right)/2;
  x.m.get(r.created[0]).geometry={x:0,y:0,width:left,height};x.m.get(r.created[3]).geometry={x:W-right,y:0,width:right,height};
  x.m.get(23).geometry={x:left,y:0,width:32,height};x.m.get(25).geometry={x:center-48,y:0,width:96,height};x.m.get(27).geometry={x:W-right-120,y:0,width:75,height};x.m.get(37).geometry={x:W-right-45,y:0,width:45,height};x.m.get(38).geometry={x:W-right-4,y:0,width:4,height};
  assert.equal(vm.runInContext('auditS10PanelProfile(r,rotation).geometryOnlyPass',x.ctx),true);
  const next=rot===1?8:1;x.ctx.next=next;
  vm.runInContext('transitionS10PanelProfile(r,rotation,next)',x.ctx);
  assert.equal(x.pane.location,expected[next][0]);assert.equal(x.pane.height,expected[next][1]);
  assert.equal(x.m.get(r.created[0]).readConfig('length',0),expected[next][2]);assert.equal(x.m.get(r.created[3]).readConfig('length',0),expected[next][3]);
  vm.runInContext('rollbackS10PanelProfile(r)',x.ctx);
  assert.deepStrictEqual(x.order(),old);assert.equal(x.pane.location,'bottom');assert.equal(x.pane.height,46);
}
assert.throws(()=>vm.runInContext('prepareS10PanelProfile(16)',mock(640,1351).ctx));
assert.throws(()=>vm.runInContext('prepareS10PanelProfile(1)',mock(640,1351,true).ctx));
console.log('PASS: all four proposed taskbar profiles, one panel/full width unchanged, fixed asymmetric pads, semantic transition and rollback, no optional portrait strip created. Mock only, no real KDE/device.');