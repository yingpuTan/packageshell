#!/bin/bash
echo "change to cefscript ..."
cd ../src

#DATE=$(date +%Y-%m-%d)
export LANG=en_US.UTF-8
DATE=`svn info . |grep Revision |awk -F ' ' '{print $2}'`

echo _CEFSCRIPT_VERSION=$DATE >  cefscript/config.lua

echo cefscript ...
targetfile=cefscript.zip
cd cefscript
rm -rf $targetfile
zip -8q -r -x*\.svn -x*\.svn\* $targetfile *
rm -rf ../cefscript.ui
mv $targetfile ../cefscript.ui.$DATE
cd ..

OUTPATH=../../server/deploy/file/client
MYNAME=cefscript.ui.$DATE
mv ${MYNAME} ${OUTPATH}/cefscript.ui