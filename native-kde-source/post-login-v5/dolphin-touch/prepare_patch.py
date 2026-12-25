from pathlib import Path
import difflib
p=Path(__file__).parent
old=p/'original'; out=p/'candidate'; out.mkdir(exist_ok=True)
def read(name): return (old/name).read_text(encoding='utf-8')
def replace(s,a,b):
    assert s.count(a)==1, (a,s.count(a))
    return s.replace(a,b,1)
h=read('kitemlistcontroller.h')
h=replace(h,'#include "kitemset.h"','#include "kitemset.h"\n#include "touchdoubletapstate.h"\n#include <QElapsedTimer>\n#include <QUrl>')
h=replace(h,'const Qt::MouseButtons buttons);\n    bool onRelease','const Qt::MouseButtons buttons, bool touch = false);\n    bool onRelease')
h=replace(h,'const Qt::MouseButtons buttons, bool touch);','const Qt::MouseButtons buttons, bool touch, bool touchDoubleActivation = false);')
h=replace(h,'    bool m_isTouchEvent;','    bool m_isTouchEvent;\n    TouchDoubleTapState<QUrl> m_touchDoubleTap;\n    QElapsedTimer m_touchClock;\n    qint64 m_lastTouchTapMs = -1;')
c=read('kitemlistcontroller.cpp')
c=replace(c,'#include <QMimeData>','#include <QMimeData>\n#include <QStyleHints>')
c=replace(c,'    KItemModelBase *oldModel = m_model;','    m_touchDoubleTap.clear();\n    KItemModelBase *oldModel = m_model;')
c=replace(c,'    KItemListView *oldView = m_view;','    m_touchDoubleTap.clear();\n    KItemListView *oldView = m_view;')
c=replace(c,'        m_model->setParent(this);','''        m_model->setParent(this);
        const auto clearTap = [this, model]() { if (m_model == model) m_touchDoubleTap.clear(); };
        connect(m_model, &KItemModelBase::itemsInserted, this, clearTap);
        connect(m_model, &KItemModelBase::itemsRemoved, this, clearTap);
        connect(m_model, &KItemModelBase::itemsMoved, this, clearTap);''')
c=replace(c,'    m_selectionMode = enabled;','    m_touchDoubleTap.clear();\n    m_selectionMode = enabled;')
c=replace(c,'bool KItemListController::keyPressEvent(QKeyEvent *event)\n{','bool KItemListController::keyPressEvent(QKeyEvent *event)\n{\n    m_touchDoubleTap.clear();')
c=replace(c,'bool KItemListController::mousePressEvent(QGraphicsSceneMouseEvent *event, const QTransform &transform)\n{','''bool KItemListController::mousePressEvent(QGraphicsSceneMouseEvent *event, const QTransform &transform)
{
    if (event->source() != Qt::MouseEventSynthesizedByQt) m_touchDoubleTap.clear();''')
c=replace(c,'    if (!onPress(event->pos(), event->modifiers(), buttons)) {','    if (!onPress(event->pos(), event->modifiers(), buttons, event->source() == Qt::MouseEventSynthesizedByQt)) {')
c=replace(c,'bool KItemListController::mouseDoubleClickEvent(QGraphicsSceneMouseEvent *event, const QTransform &transform)\n{','''bool KItemListController::mouseDoubleClickEvent(QGraphicsSceneMouseEvent *event, const QTransform &transform)
{
    // Qt may synthesize a mouse double-click from the same touch sequence.
    // Keep the gesture's existing mouse-press routing but do not activate twice.
    if (m_view && event->button() == Qt::LeftButton && event->source() == Qt::MouseEventSynthesizedByQt
        && !m_singleClickActivationEnforced && !m_view->style()->styleHint(QStyle::SH_ItemView_ActivateItemOnSingleClick)
        && (m_isTouchEvent || (m_touchClock.isValid() && m_lastTouchTapMs >= 0
            && m_touchClock.elapsed() - m_lastTouchTapMs <= QApplication::styleHints()->mouseDoubleClickInterval()))) {
        m_mousePress = true;
        return false;
    }''')
c=replace(c,'        if (scrollerWasActive) {\n            return;','        if (scrollerWasActive) {\n            m_touchDoubleTap.clear();\n            return;')
c=replace(c,'        if (m_dragActionOrRightClick) {\n            m_dragActionOrRightClick = false;\n        } else {\n            onPress(tap->position().toPoint(), Qt::NoModifier, Qt::LeftButton);\n            onRelease(transform.map(tap->position()), Qt::NoModifier, Qt::LeftButton, true);\n        }','''        if (m_dragActionOrRightClick || m_isSwipeGesture || m_pinchGestureInProgress) {
            m_touchDoubleTap.clear();
            m_dragActionOrRightClick = false;
        } else {
            bool activate = false;
            const bool single = m_view->style()->styleHint(QStyle::SH_ItemView_ActivateItemOnSingleClick) || m_singleClickActivationEnforced;
            if (!single && !m_selectionMode && m_model && m_pressedIndex && *m_pressedIndex < m_model->count()
                && !m_view->isAboveExpansionToggle(*m_pressedIndex, pressedMousePos)
                && !m_view->isAboveSelectionToggle(*m_pressedIndex, pressedMousePos)) {
                const QUrl url = m_model->data(*m_pressedIndex).value(QByteArrayLiteral("url")).toUrl();
                // Non-file models retain the ordinary upstream single-touch behavior.
                if (url.isValid() && !url.isEmpty()) {
                    if (!m_touchClock.isValid()) m_touchClock.start();
                    m_lastTouchTapMs = m_touchClock.elapsed();
                    const auto hints = QApplication::styleHints();
                    activate = m_touchDoubleTap.tap(url, pressedMousePos.x(), pressedMousePos.y(), m_lastTouchTapMs,
                        hints->mouseDoubleClickInterval(), hints->touchDoubleTapDistance());
                } else {
                    m_touchDoubleTap.clear();
                    activate = true;
                }
            } else {
                m_touchDoubleTap.clear();
            }
            onPress(tap->position().toPoint(), Qt::NoModifier, Qt::LeftButton, true);
            onRelease(pressedMousePos, Qt::NoModifier, Qt::LeftButton, true, activate);
        }''')
c=replace(c,'    if (tap->state() == Qt::GestureStarted) {\n        m_dragActionOrRightClick = false;','    if (tap->state() == Qt::GestureCanceled) m_touchDoubleTap.clear();\n    if (tap->state() == Qt::GestureStarted) {\n        m_dragActionOrRightClick = false;')
c=replace(c,'    if (tap->state() == Qt::GestureFinished) {\n        // if a pinch','    if (tap->state() == Qt::GestureFinished) {\n        m_touchDoubleTap.clear();\n        // if a pinch')
c=replace(c,'    if (pinch->state() == Qt::GestureStarted) {','    if (pinch->state() == Qt::GestureStarted) {\n        m_touchDoubleTap.clear();')
c=replace(c,'    if (swipe->state() == Qt::GestureStarted) {','    if (swipe->state() == Qt::GestureStarted) {\n        m_touchDoubleTap.clear();')
c=replace(c,'    if (twoTap->state() == Qt::GestureStarted) {','    if (twoTap->state() == Qt::GestureStarted) {\n        m_touchDoubleTap.clear();')
c=replace(c,'void KItemListController::slotViewScrollOffsetChanged(qreal current, qreal previous)\n{','void KItemListController::slotViewScrollOffsetChanged(qreal current, qreal previous)\n{\n    if (current != previous) m_touchDoubleTap.clear();')
c=replace(c,'bool KItemListController::onPress(const QPointF &pos, const Qt::KeyboardModifiers modifiers, const Qt::MouseButtons buttons)','bool KItemListController::onPress(const QPointF &pos, const Qt::KeyboardModifiers modifiers, const Qt::MouseButtons buttons, bool touch)')
c=replace(c,'        if (m_selectionManager->selectedItems().count() == 1 && m_view->isAboveText','        if (!touch && m_selectionManager->selectedItems().count() == 1 && m_view->isAboveText')
c=replace(c,'const Qt::MouseButtons buttons, bool touch)\n{\n    const QPointF pressedMousePos','const Qt::MouseButtons buttons, bool touch, bool touchDoubleActivation)\n{\n    const QPointF pressedMousePos')
c=replace(c,'emitItemActivated = touch && !m_selectionMode;','emitItemActivated = touch && !m_selectionMode && touchDoubleActivation;')
patch=[]
for name,content in [('kitemlistcontroller.h',h),('kitemlistcontroller.cpp',c),('touchdoubletapstate.h',(p/'touchdoubletapstate.h').read_text())]:
    dst=out/name;dst.write_text(content,encoding='utf-8',newline='\n')
    base='src/kitemviews/'+name
    before=read(name) if (old/name).exists() else ''
    patch.extend(difflib.unified_diff(before.splitlines(True),content.splitlines(True),fromfile='a/'+base if before else '/dev/null',tofile='b/'+base))
(p/'dolphin-touch-doubletap.patch').write_text(''.join(patch),encoding='utf-8',newline='\n')
print('patch bytes', (p/'dolphin-touch-doubletap.patch').stat().st_size)
