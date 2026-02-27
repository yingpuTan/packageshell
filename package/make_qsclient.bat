@echo set evn...
@set path=C:\Program Files\winrar;%path%

@echo ui ...
@set targetfile=ui.zip
@if exist %targetfile% del %targetfile% /q /s
@winrar.exe a -X*\.svn -X*\.svn\* %targetfile% app behavior exctrl ui main.lua
@if exist ui.pkg del ui.pkg /q /s
@if exist %targetfile% ren %targetfile% ui.pkg

@echo facade ...
@set targetfile=facade.zip
@if exist %targetfile% del %targetfile% /q /s
@winrar.exe a -r -ep1 -X*\.svn -X*\.svn\* %targetfile% facade\
@if exist facade.ui del facade.ui /q /s
@if exist %targetfile% ren %targetfile% facade.ui

@echo doc ...
@set targetfile=doc.zip
@if exist %targetfile% del %targetfile% /q /s
@winrar.exe a -r -ep1 -X*\.svn -X*\.svn\* %targetfile% doc\
@if exist doc.ui del doc.ui /q /s
@if exist %targetfile% ren %targetfile% doc.ui

@echo cefscript ...
@set targetfile=cefscript.zip
@if exist %targetfile% del %targetfile% /q /s
@winrar.exe a -r -ep1 -X*\.svn -X*\.svn\* %targetfile% cefscript\
@if exist cefscript.ui del cefscript.ui /q /s
@if exist %targetfile% ren %targetfile% cefscript.ui

@echo ctrl ...
@set targetfile=ctrl.zip
@if exist %targetfile% del %targetfile% /q /s
@winrar.exe a -r -ep1 -X*\.svn -X*\.svn\* %targetfile% ctrl\
@if exist ctrl.ui del ctrl.ui /q /s
@ren %targetfile% ctrl.ui

@echo qsclient\html ...
@set targetfile=qsclient\html.zip
@if exist %targetfile% del %targetfile% /q /s
@winrar.exe a -r -ep1 -X*\.svn -X*\.svn\* %targetfile% qsclient\html\
@if exist qsclient\html.ui del qsclient\html.ui /q /s
@ren %targetfile% html.ui

@echo wscite\ui ...
@set targetfile=wscite\ui.zip
@if exist %targetfile% del %targetfile% /q /s
@winrar.exe a -ep1 -X*\.svn -X*\.svn\* %targetfile% wscite\ui wscite\ext
@if exist wscite\ui.pkg del wscite\ui.pkg /q /s
@ren %targetfile% ui.pkg

@echo wscite\html ...
@set targetfile=wscite\html.zip
@if exist %targetfile% del %targetfile% /q /s
@winrar.exe a -r -ep1 -X*\.svn -X*\.svn\* %targetfile% wscite\html\
@if exist wscite\html.ui del wscite\html.ui /q /s
@ren %targetfile% html.ui

@set targetfile=..\qstudio.rar
@if exist %targetfile% del %targetfile% /q /s
@winrar.exe a -m5 -t -r -ed -agYYYY-MM-DD -X*\.svn -X*\.svn\* -X*\qsclient\update\updatetemp -X*\qsclient\update\updatetemp\* -X*\qsclient\users -X*\qsclient\users\* -X*\qsclient\html -X*\qsclient\html\* -X*\wscite\*.cfg -X*\*.log -X*\log\*.log -X*\app -X*\app\* -X*\facade -X*\facade\* -X*\hexin -X*\behavior -X*\behavior\* -X*\exctrl -X*\exctrl\* -X*\ui -X*\ui\* -X*\wscite\html -X*\wscite\html\* -X*\wscite\ext -X*\wscite\ext\* -X*\wscite\SciTE.session -X*\make_qsclient.bat -X..\src\main.lua -X..\src\mfcuiup.exe -X..\src\log.db -X*\ctrl -X*\ctrl\* -X*\financesetting.csv %targetfile% ..\src
@echo package created.

@echo delete ...
@if exist ui.pkg del ui.pkg /q /s
@if exist facade.ui del facade.ui /q /s
@if exist doc.ui del doc.ui /q /s
@if exist cefscript.ui del cefscript.ui /q /s
@if exist ctrl.ui del ctrl.ui /q /s
@if exist html.ui del html.ui /q /s
@if exist qsclient\html.ui del qsclient\html.ui /q /s
@if exist wscite\ui.pkg del wscite\ui.pkg /q /s
@if exist wscite\html.ui del wscite\html.ui /q /s
