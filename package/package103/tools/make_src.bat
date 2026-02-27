@echo set evn...

@set path="%~dp0\WinRAR";%path%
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

