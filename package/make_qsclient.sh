#!/bin/bash
version=$1

echo "change to src ..."
cd ../src

echo ui ...
targetfile=ui.zip
rm -rf $targetfile
zip -8q -r -x*\.svn -x*\.svn\* $targetfile app behavior exctrl ui main.lua
rm -rf  ui.pkg 
mv $targetfile ui.pkg

echo facade ...
targetfile=facade.zip
cd facade
rm -rf $targetfile
zip -8q -r -x*\.svn -x*\.svn\* $targetfile *
rm -rf ../facade.ui
mv $targetfile ../facade.ui
cd ..

echo doc ...
targetfile=doc.zip
cd doc
rm -rf $targetfile
zip -8q -r -x*\.svn -x*\.svn\* $targetfile *
rm -rf ../doc.ui
mv $targetfile ../doc.ui
cd ..

echo cefscript ...
targetfile=cefscript.zip
cd cefscript
rm -rf $targetfile
zip -8q -r -x*\.svn -x*\.svn\* $targetfile *
rm -rf ../cefscript.ui
mv $targetfile ../cefscript.ui
cd ..

echo ctrl ...
targetfile=ctrl.zip
cd ctrl
rm -rf $targetfile
zip -8q -r -x*\.svn -x*\.svn\* $targetfile *
rm -rf ../ctrl.ui
mv $targetfile ../ctrl.ui
cd ..

echo qsclient/html ...
cd qsclient/html
targetfile=html.zip
rm -rf $targetfile
zip -8q -r -x*\.svn -x*\.svn\* $targetfile *
rm -rf ../html.ui
mv $targetfile ../html.ui
cd ../..

echo wscite/ui ...
cd wscite
targetfile=ui.zip
rm -rf $targetfile
zip -8q -r -x*\.svn -x*\.svn\* $targetfile ui ext
rm -rf ui.pkg
mv $targetfile ui.pkg
cd ..

echo wscite/html ...
cd wscite/html
targetfile=html.zip
rm -rf $targetfile
zip -8q -r -x*\.svn -x*\.svn\* $targetfile *
rm -rf ../html.ui 
mv $targetfile ../html.ui
cd ../..

startV=`cat ext.cfg|grep version`
echo package ...
cd ..
export LANG=en_US.UTF-8
revision=`svn info . |grep "Last Changed Rev" |awk -F ': ' '{print $2}'`
if [ -n "$version" ]; then
   newV="version=$version.$revision"
else
    start_1=$(echo $startV|cut -d '.' -f 1)
    start_2=$(echo $startV|cut -d '.' -f 2)
    start_3=$(echo $startV|cut -d '.' -f 3)
    newV=$start_1.$start_2.$start_3.$revision
fi
sed -i "s/version=.*/$newV/g"  src/ext.cfg

#svn ci src/ext.cfg -m "build by : "`echo ${BUILD_TAG}` --username daizhenyu --password daizhenyu --no-auth-cache --non-interactive

targetfile=qstudio_$revision.zip
rm -rf $targetfile
zip -8q -r  -x*\.svn -x*\.svn/* -x*/qsclient/update/updatetemp -x*/qsclient/update/updatetemp/* -x*/qsclient/users -x*/qsclient/users/* -x*/qsclient/html -x*/qsclient/html/* -x*/wscite/*.cfg -x*/*.log -x*/log/*.log -x*/app -x*/app/* -x*/facade -x*/facade/* -x*/doc -x*/doc/* -x*/cefscript -x*/cefscript/* -x*/hexin -x*/behavior -x*/behavior/* -x*/exctrl -x*/exctrl/* -x*/ui -x*/ui/* -x*/wscite/html -x*/wscite/html/* -x*/wscite/ext -x*/wscite/ext/* -x*/wscite/SciTE.session -x*/make_qsclient.bat -x src/main.lua -x src/mfcuiup.exe -x src/log.db -x*/ctrl -x*/ctrl/* -x*/financesetting.csv $targetfile src
echo split ...
split -b 9m -d -a 1 $targetfile ${targetfile}.part
echo package created!

#echo delete ...
rm -rf ui.pkg  facade.ui  doc.ui  cefscript.ui  ctrl.ui  qsclient\html.ui  wscite\ui.pkg  wscite\html.ui 

#copy and commit
BASENAME=${targetfile}.part
MYNAME=${targetfile}.part*
POSTFIX=.jenkins_release.tgz

#to svn for jenkins sync out
OUTPATH=${WORKSPACE}/jenkins_release/quants/qsclient/
cp ${MYNAME} ${OUTPATH}
rm -rf ${MYNAME} $targetfile
cd ${OUTPATH}
#rename
NUM=`ls ${targetfile}.part*|wc -l`
for((i=0;i<$NUM;i++))
do
  mv ${BASENAME}$i ${BASENAME}$i$POSTFIX
done
svn add ${MYNAME}
svn ci ${MYNAME} -m "build by : "`echo ${BUILD_TAG}` --username quant --password 10jqka --no-auth-cache --non-interactive
