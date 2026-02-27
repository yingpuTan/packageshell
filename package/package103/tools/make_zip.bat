echo set evn...
set src="%~dp0..\output\"
set path="%~dp0WinRAR";%path%
echo ui ...
set targetfile=output.zip
if exist %targetfile% del %targetfile% /q /s
winrar.exe a -r -ep1 %targetfile% %src%
del %src% /q /s
move %targetfile% %src%/%targetfile%