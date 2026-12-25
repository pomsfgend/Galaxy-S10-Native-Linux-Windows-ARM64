#!/usr/bin/python3
"""Explicit user click: ask the existing KWin virtual keyboard to show."""
import subprocess,time
BUS=('/usr/bin/gdbus','call','--session','--dest','org.kde.KWin','--object-path','/VirtualKeyboard','--method')
IFACE='org.kde.kwin.VirtualKeyboard'
def call(args):
 return subprocess.run(args,check=True,stdout=subprocess.PIPE,stderr=subprocess.PIPE,encoding='utf-8',timeout=5).stdout.strip()
def prop(name,runner=call):
 out=runner((*BUS,'org.freedesktop.DBus.Properties.Get',IFACE,name))
 if out=='(<true>,)':return True
 if out=='(<false>,)':return False
 raise ValueError('unexpected KWin property response')
def notify(text):
 try:
  call(('/usr/bin/gdbus','call','--session','--dest','org.freedesktop.Notifications','--object-path','/org/freedesktop/Notifications','--method','org.freedesktop.Notifications.Notify','S10 Keyboard','0','input-keyboard','Экранная клавиатура',text,'[]','{}','6000'))
 except (OSError,ValueError,subprocess.SubprocessError):print(text)
def activate(runner=call,report=notify,sleep=time.sleep):
 try:
  # Allow the ordinary launcher menu to close and focus to return to the app.
  sleep(.3)
  if not prop('available',runner):report('Экранная клавиатура KDE недоступна.');return False
  if not prop('activeClientSupportsTextInput',runner):report('Текущее приложение не поддерживает текстовый ввод Wayland. Выберите текстовое поле или откройте Writer в Wayland.');return False
  runner((*BUS,IFACE+'.forceActivate'))
  sleep(.4)
  if not prop('visible',runner):report('KDE не смог показать клавиатуру. Выберите текстовое поле и попробуйте ещё раз.');return False
  return True
 except (OSError,ValueError,subprocess.SubprocessError):
  report('Не удалось связаться с клавиатурой KDE.');return False
if __name__=='__main__':raise SystemExit(0 if activate() else 1)
