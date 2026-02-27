@echo set evn...

@set path="%~dp0\WinRAR";%path%
@echo ui ...
@set targetfile=ui.zip
@if exist %targetfile% del %targetfile% /q /s
@winrar.exe a -X*\.svn -X*\.svn\* %targetfile% app ui
@if exist ui.pkg del ui.pkg /q /s
@if exist %targetfile% ren %targetfile% ui.pkg
rd /s /q app

@echo cefscript ...
@set targetfile=cefscript.zip
@if exist %targetfile% del %targetfile% /q /s
@winrar.exe a -r -ep1 -X*\.svn -X*\.svn\* %targetfile% cefscript\
@if exist cefscript.ui del cefscript.ui /q /s
@if exist %targetfile% ren %targetfile% cefscript.ui
rd /s /q cefscript

