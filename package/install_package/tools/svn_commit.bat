set src="%~dp0..\output\"
set targetfile=output.zip
copy %src%\THS_*.exe C:\svn\qsclient\exe\
svn add C:\svn\qsclient\exe\*.exe
svn ci C:\svn\qsclient\exe\*.exe -m "update" --username quant --password 10jqka --no-auth-cache --non-interactive