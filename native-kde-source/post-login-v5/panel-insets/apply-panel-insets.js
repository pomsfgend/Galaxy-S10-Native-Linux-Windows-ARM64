// Evaluate only in the owning Plasma user's session, after backup and inventory.
// This ordinary panel prototype deliberately refuses existing top/other panels.
function applyS10PanelInsets() {
    if (screenCount !== 1) throw Error('Expected exactly one screen');
    const existing = panels();
    if (existing.length !== 1 || existing[0].location !== 'bottom' || existing[0].screen !== 0)
        throw Error('Expected one existing bottom panel; no duplicate or replacement');
    const b = existing[0];
    const g = screenGeometry(b.screen);
    const short = Math.min(g.width,g.height);
    const margin=48, topHeight=48;
    if (!Number.isFinite(short) || short < 600 || short > 1000) throw Error('Unexpected logical display size');
    // Use short side even in landscape. A fixed safe custom length thus remains
    // inside rounded corners after rotation; no background geometry event loop.
    const length = Math.floor(short - 2*margin);
    if (length < 504) throw Error('Panel too narrow');
    const previous={id:b.id,screen:b.screen,alignment:b.alignment,offset:b.offset,lengthMode:b.lengthMode,
                    length:b.length,minimumLength:b.minimumLength,maximumLength:b.maximumLength,
                    widgetIds:Array.from(b.widgetIds)};
    let t;
    try {
        t = new Panel();
        if (!t || t.screen !== b.screen || t.widgetIds.length !== 0) throw Error('Unexpected new panel');
        t.location='top'; t.hiding='none'; t.floating=false; t.lengthMode='fill'; t.height=topHeight;
        b.alignment='center'; b.offset=0; b.minimumLength=length; b.maximumLength=length; b.lengthMode='custom';
        b.length=length;
        if (JSON.stringify(Array.from(b.widgetIds))!==JSON.stringify(previous.widgetIds)) throw Error('Applets changed');
        const receipt={previous:previous,topId:t.id,topHeight:topHeight,length:length,originalGeometry:{width:g.width,height:g.height}};
        print(JSON.stringify(receipt));
        return receipt;
    } catch (e) {
        // Restoring persisted defaults may depend on normal Plasma config flush.
        b.alignment=previous.alignment; b.offset=previous.offset; b.maximumLength=previous.maximumLength;
        b.minimumLength=previous.minimumLength; b.lengthMode=previous.lengthMode; b.length=previous.length;
        if (t && t.widgetIds.length===0) t.remove();
        throw e;
    }
}
applyS10PanelInsets();
