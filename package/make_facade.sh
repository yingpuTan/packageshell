#!/bin/bash
echo "change to facade ..."
cd ../src

#DATE=$(date +%Y-%m-%d)
export LANG=en_US.UTF-8
DATE=`svn info . |grep Revision |awk -F ' ' '{print $2}'`

echo _FACADE_VERSION=$DATE >  facade/config.lua

echo facade ...
targetfile=facade.zip
cd facade
rm -rf $targetfile
zip -8q -r -x*\.svn -x*\.svn\* $targetfile *
rm -rf ../facade.ui
mv $targetfile ../facade.ui.$DATE
cd ..

OUTPATH=../../server/deploy/file/client
MYNAME=facade.ui.$DATE
mv ${MYNAME} ${OUTPATH}/facade.ui
