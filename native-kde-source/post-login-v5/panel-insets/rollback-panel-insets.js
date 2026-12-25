// Supply the exact saved receipt object from apply-panel-insets.js.
// No unrelated panel removed, no applet touched.
function rollbackS10PanelInsets(receipt) {
    const b=panelById(receipt.previous.id), t=panelById(receipt.topId), old=receipt.previous;
    if (!b || !t || b.location!=='bottom' || t.location!=='top' || b.screen!==old.screen || t.screen!==old.screen
        || t.widgetIds.length!==0 || JSON.stringify(Array.from(b.widgetIds))!==JSON.stringify(old.widgetIds))
        throw Error('Panel layout changed; refuse automatic rollback');
    b.alignment=old.alignment; b.offset=old.offset; b.maximumLength=old.maximumLength;
    b.minimumLength=old.minimumLength; b.lengthMode=old.lengthMode; b.length=old.length;
    t.remove(); print('Restored prior bottom panel and removed exact test strip');
}
