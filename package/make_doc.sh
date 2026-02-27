#!/bin/bash
echo "change to doc ..."
cd ../src

#DATE=$(date +%Y-%m-%d)
export LANG=en_US.UTF-8
DATE=`svn info . |grep Revision |awk -F ' ' '{print $2}'`

echo _DOC_VERSION=$DATE >  doc/config.lua

echo doc ...
targetfile=doc.zip
cd doc
rm -rf $targetfile
zip -8q -r -x*\.svn -x*\.svn\* $targetfile *
rm -rf ../doc.ui
mv $targetfile ../doc.ui.$DATE
cd ..

OUTPATH=../../server/deploy/file/client
MYNAME=doc.ui.$DATE
mv ${MYNAME} ${OUTPATH}/doc.ui