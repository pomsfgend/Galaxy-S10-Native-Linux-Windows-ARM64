// Revised responsive profile, source-only. User must approve preview and actual layout before activation.
// This script never runs automatically and never creates a Panel.
const originalIDs = [23,24,25,26,27,37,38];
const originalTypes = ['org.kde.plasma.kickoff','org.kde.plasma.pager','org.kde.plasma.icontasks','org.kde.plasma.marginsseparator','org.kde.plasma.systemtray','org.kde.plasma.digitalclock','org.kde.plasma.showdesktop'];
const spacerType = 'org.kde.plasma.panelspacer';
// Portrait taskbar opposite camera, landscape taskbar on camera edge.
// Values are illustrative logical-pixel proposal, not measured physical hole geometry.
const profiles = {
    1:{rotation:1,edge:'bottom',height:46,left:24,right:24,portraitWidgets:'top-left'},
    2:{rotation:2,edge:'bottom',height:92,left:24,right:68,portraitWidgets:null},
    4:{rotation:4,edge:'top',height:46,left:24,right:24,portraitWidgets:'bottom-right'},
    8:{rotation:8,edge:'top',height:92,left:68,right:24,portraitWidgets:null}
};
function profileFor(rotation) { const profile=profiles[rotation]; if(!profile)throw Error('Unknown rotation');return profile; }
function orderedWidgets(p) {
    return Array.from(p.widgets()).sort((a,b)=>a.index-b.index);
}
function ids(p) { return orderedWidgets(p).map(w=>Number(w.id)); }
function same(a,b) { return JSON.stringify(a)===JSON.stringify(b); }
function panelGate() {
    const all=panels();
    if(screenCount!==1 || all.length!==1 || Number(all[0].id)!==22 || Number(all[0].screen)!==0)
        throw Error('Expected only original Panel22 on screen0');
    return all[0];
}
function setOrder(p,desired) {
    // v6.8.4 Widget::setIndex clamps the insertion index after removal.
    // Moving each desired item to index zero in reverse order avoids the
    // last-index special case and preserves all existing applet identities.
    for(let i=desired.length-1;i>=0;i--) {
        const w=p.widgetById(desired[i]);
        if(!w) throw Error('Missing applet '+desired[i]);
        w.index=0;
        if(Number(w.index)!==0) throw Error('Panel order did not update');
    }
    if(!same(ids(p),desired)) throw Error('Exact applet order check failed');
}
function writeSpacer(w,expand,length) {
    if(!w || w.type!==spacerType) throw Error('Spacer unavailable');
    w.currentConfigGroup=['General'];
    w.writeConfig('expanding',expand);
    if(!expand) w.writeConfig('length',length);
    w.reloadConfig();
}
function snapshot(p) {
    const task=p.widgetById(25);
    task.currentConfigGroup=['General'];
    return {location:p.location,lengthMode:p.lengthMode,height:Number(p.height),hiding:p.hiding,
        alignment:p.alignment,offset:Number(p.offset),floating:p.floating,opacity:p.opacity,
        fillPresent:Array.from(task.configKeys).includes('fill'),fill:task.readConfig('fill',true),
        order:ids(p)};
}
function restoreSemantic(p,old,created) {
    // Only the IDs created by this invocation may be removed.
    for(const id of created.slice().reverse()) {
        const w=p.widgetById(id);
        if(w) { if(w.type!==spacerType) throw Error('Created ID changed type'); w.remove(); }
    }
    const task=p.widgetById(25);
    task.currentConfigGroup=['General'];
    task.writeConfig('fill',old.fill);
    task.reloadConfig();
    p.location=old.location;
    p.height=old.height;
    p.hiding=old.hiding;
    p.floating=old.floating;
    p.opacity=old.opacity;
    // We never changed width mode/alignment/offset; preserve exact originals.
    if(p.lengthMode!==old.lengthMode || p.alignment!==old.alignment || Number(p.offset)!==old.offset)
        throw Error('Unexpected width/alignment drift; use verified scoped backup');
    setOrder(p,old.order);
}
function preflightS10PanelProfile(rotation) {
    const profile=profileFor(rotation),p=panelGate(),g=screenGeometry(0);
    const original=orderedWidgets(p),W=Number(g.width),H=Number(g.height);
    if(p.location!=='bottom'||p.lengthMode!=='fill'||p.alignment!=='center'||Number(p.offset)!==0||
       !same(original.map(w=>Number(w.id)),originalIDs)||!same(original.map(w=>w.type),originalTypes))
        throw Error('Original layout changed; do not overwrite');
    const portrait=rotation===1||rotation===4;
    if((portrait&&!(Math.abs(W-640)<=1&&Math.abs(H-1351)<=1))||
       (!portrait&&!(Math.abs(H-640)<=1&&Math.abs(W-1351)<=1)))
        throw Error('Current logical orientation does not match calibrated rotation');
    const measured=original.map(w=>({id:Number(w.id),width:Number(w.geometry&&w.geometry.width),height:Number(w.geometry&&w.geometry.height)}));
    if(measured.some(m=>!Number.isFinite(m.width)||m.width<0)) throw Error('Actual current applet geometry unavailable');
    const fixedWidth=measured.filter(m=>m.id!==25).reduce((a,m)=>a+m.width,0);
    const estimatedRoom=W-profile.left-profile.right-fixedWidth;
    // The existing icon manager can shrink; geometry at a changed panel height needs actual validation.
    const result={profile,actualScreen:{width:W,height:H},originalIDs:ids(p),currentHeight:p.height,measured,
        estimatedRoom,minimumPlanningBudget:96,preflightPass:estimatedRoom>=96,note:'Planning check only; final actual geometry required after reversible commit'};
    print(JSON.stringify(result));return result;
}
function prepareS10PanelProfile(rotation) {
    const profile=profileFor(rotation);
    const p=panelGate(), g=screenGeometry(0);
    const original=orderedWidgets(p);
    if(p.location!=='bottom'||p.lengthMode!=='fill'||p.alignment!=='center'||Number(p.offset)!==0||
       !same(original.map(w=>Number(w.id)),originalIDs)||!same(original.map(w=>w.type),originalTypes))
        throw Error('Original layout changed; do not overwrite');
    if(![640,1351,1352].includes(Math.round(g.width))||![640,1351,1352].includes(Math.round(g.height)))
        throw Error('Unexpected logical output geometry');
    if(!Array.from(knownWidgetTypes).includes(spacerType)) throw Error('Built-in spacer unavailable');
    const before=snapshot(p), created=[];
    try {
        const fixedLeft=p.addWidget(spacerType); created.push(Number(fixedLeft.id)); writeSpacer(fixedLeft,false,profile.left);
        const flexLeft=p.addWidget(spacerType); created.push(Number(flexLeft.id)); writeSpacer(flexLeft,true,0);
        const flexRight=p.addWidget(spacerType); created.push(Number(flexRight.id)); writeSpacer(flexRight,true,0);
        const fixedRight=p.addWidget(spacerType); created.push(Number(fixedRight.id)); writeSpacer(fixedRight,false,profile.right);
        if(new Set(created).size!==4||created.some(id=>originalIDs.includes(id))) throw Error('Unexpected spacer IDs');
        const desired=[created[0],23,24,created[1],25,created[2],26,27,37,38,created[3]];
        const receipt={panel:22,before,created,desired,initialRotation:rotation,profile,observedGeometry:{width:g.width,height:g.height},
            status:'new invisible spacers created; wait for persisted AppletOrder before commit'};
        print(JSON.stringify(receipt)); return receipt;
    } catch(e) {
        for(const id of created.slice().reverse()) {
            const w=p.widgetById(id);
            if(w&&w.type===spacerType) w.remove();
        }
        throw e;
    }
}
function commitS10PanelProfile(receipt,rotation) {
    const profile=profileFor(rotation);
    if(rotation!==receipt.initialRotation)throw Error('Rotation changed during prepare; abort and reprepare');
    const p=panelGate();
    if(!receipt||receipt.panel!==22||receipt.created.length!==4||receipt.created.some(id=>originalIDs.includes(id)))
        throw Error('Invalid prepared receipt');
    if(p.location!==receipt.before.location||p.lengthMode!=='fill'||Number(p.height)!==receipt.before.height)
        throw Error('Panel changed since spacer preparation');
    const actual=orderedWidgets(p), actualIDs=actual.map(w=>Number(w.id));
    if(actual.length!==receipt.desired.length||
       !same(actual.map(w=>Number(w.index)),actual.map((w,i)=>i))||
       !same(actualIDs.filter(id=>originalIDs.includes(id)),originalIDs)||
       !same(actualIDs.slice().sort((a,b)=>a-b),receipt.desired.slice().sort((a,b)=>a-b)))
        throw Error('AppletOrder not settled or changed; no commit');
    for(let i=0;i<receipt.created.length;i++) {
        const w=p.widgetById(receipt.created[i]);
        if(!w||w.type!==spacerType) throw Error('Wrong prepared spacer type');
    }
    try {
        setOrder(p,receipt.desired);
        const task=p.widgetById(25);
        task.currentConfigGroup=['General']; task.writeConfig('fill',false); task.reloadConfig();
        p.location=profile.edge; p.height=profile.height; p.hiding='none'; p.floating=false; p.opacity='adaptive';
        // Never set length/minimumLength/maximumLength or create a new panel.
        if(p.location!==profile.edge||p.lengthMode!=='fill'||p.alignment!==receipt.before.alignment||
           Number(p.offset)!==receipt.before.offset||Number(p.height)<profile.height||p.floating||
           p.hiding!=='none'||p.opacity!=='adaptive'||!same(ids(p),receipt.desired))
            throw Error('Panel property readback mismatch');
        receipt.initialEdge=profile.edge; receipt.status='layout configured; verify settled geometry separately';
        print(JSON.stringify(receipt));return receipt;
    } catch(e) { restoreSemantic(p,receipt.before,receipt.created); throw e; }
}
function abortPreparedS10PanelProfile(receipt) {
    const p=panelGate();
    if(!receipt||receipt.panel!==22||p.location!==receipt.before.location||p.lengthMode!=='fill')
        throw Error('Not the unchanged prepared panel');
    const actual=Array.from(p.widgets()).map(w=>Number(w.id)).sort((a,b)=>a-b);
    if(!same(actual,receipt.desired.slice().sort((a,b)=>a-b))) throw Error('Prepared layout changed; do not remove');
    for(const id of receipt.created) {
        const w=p.widgetById(id);
        if(!w||w.type!==spacerType||originalIDs.includes(id)) throw Error('Wrong prepared spacer');
    }
    for(const id of receipt.created.slice().reverse()) p.widgetById(id).remove();
    print(JSON.stringify({aborted:true,remaining:Array.from(p.widgets()).map(w=>Number(w.id))}));
}
function rollbackS10PanelProfile(receipt) {
    const p=panelGate();
    if(!receipt||receipt.panel!==22||!same(ids(p),receipt.desired)||!['top','bottom'].includes(p.location)||p.lengthMode!=='fill')
        throw Error('Layout changed since candidate; no automatic rollback');
    if(receipt.created.length!==4||receipt.created.some(id=>originalIDs.includes(id))) throw Error('Invalid receipt');
    for(const id of receipt.created) if(p.widgetById(id).type!==spacerType) throw Error('Invalid spacer identity');
    restoreSemantic(p,receipt.before,receipt.created);
    print(JSON.stringify({restored:true,order:ids(p),location:p.location,lengthMode:p.lengthMode}));
}
function auditS10PanelProfile(receipt,rotation) {
    const profile=profileFor(rotation);
    const p=panelGate(),g=screenGeometry(0);
    if(!same(ids(p),receipt.desired)) throw Error('Unexpected order during settled validation');
    const items=orderedWidgets(p).map(w=>({id:Number(w.id),type:w.type,geometry:w.geometry}));
    const find=id=>items.find(x=>x.id===id).geometry;
    const edgeL=find(receipt.created[0]),edgeR=find(receipt.created[3]);
    const width=Number(g.width), tolerance=3;
    const core=[23,25,27,37,38].map(find);
    const edgesFit=edgeL.width>=profile.left-tolerance&&edgeR.width>=profile.right-tolerance;
    const coreInside=core.every(r=>r&&r.width>0&&r.x>=profile.left-tolerance&&r.x+r.width<=width-profile.right+tolerance);
    const task=find(25), centerError=Math.abs(task.x+task.width/2-(profile.left+width-profile.right)/2); const centered=centerError<=24;
    const report={geometry:{width:g.width,height:g.height},panel:{id:p.id,location:p.location,lengthMode:p.lengthMode,height:p.height,hiding:p.hiding,floating:p.floating,opacity:p.opacity},items,edgesFit,coreInside,centerError,centered,
        geometryOnlyPass:edgesFit&&coreInside&&centered&&p.location===profile.edge&&p.lengthMode==='fill'&&Number(p.height)>=profile.height&&p.hiding==='none'&&!p.floating};
    print(JSON.stringify(report));return report;
}
function transitionS10PanelProfile(receipt,fromRotation,toRotation) {
    const p=panelGate(), from=profileFor(fromRotation), to=profileFor(toRotation);
    if(!same(ids(p),receipt.desired)||p.location!==from.edge||p.lengthMode!=='fill'||p.hiding!=='none'||p.floating||p.opacity!=='adaptive'||p.alignment!==receipt.before.alignment||Number(p.offset)!==receipt.before.offset||Number(p.height)<from.height)
        throw Error('Current panel changed; no profile transition');
    const left=p.widgetById(receipt.created[0]),right=p.widgetById(receipt.created[3]);
    for(const id of receipt.created)if(!p.widgetById(id)||p.widgetById(id).type!==spacerType)throw Error('Spacer changed');
    left.currentConfigGroup=['General'];right.currentConfigGroup=['General'];
    if(Number(left.readConfig('length',-1))!==from.left||Number(right.readConfig('length',-1))!==from.right)throw Error('Padding changed');
    if(fromRotation===toRotation) { print(JSON.stringify({profile:to,edge:p.location,noChange:true}));return; }
    try {
        writeSpacer(left,false,to.left);writeSpacer(right,false,to.right);
        p.height=to.height;p.location=to.edge;
        if(p.location!==to.edge||p.lengthMode!=='fill'||Number(p.height)<to.height)throw Error('Profile readback failed');
    }catch(e){writeSpacer(left,false,from.left);writeSpacer(right,false,from.right);p.height=from.height;p.location=from.edge;throw e;}
    print(JSON.stringify({profile:to,edge:p.location,lengthMode:p.lengthMode}));
}
// No automatic invocation. No portrait widget strip is created by these functions.
// Stage prepareS10PanelProfile(rotation), wait persisted order, then commitS10PanelProfile(receipt,rotation), only after explicit approval.
