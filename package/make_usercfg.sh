MODULE="$1"
BASENAME=`basename $MODULE`
DIRNAME=`dirname $MODULE`
MYNAME=${WORKSPACE}/quant/trunk/desktop/package/usercfg/${MODULE}
OUTNAME=${BASENAME}`svn info ${MYNAME} |grep Revision|awk -F ' ' '{print "." $2}'`

#to svn for normal server
OUTPATH=${WORKSPACE}/quant/release/quants/file/
mkdir -p ${OUTPATH}
cd ${OUTPATH}

if [ -d "${MYNAME}" ]; then
    svn export ${MYNAME} ${OUTNAME}
    tar zcf ${OUTNAME}.tgz ${OUTNAME}
    rm -rf {OUTNAME}
    OUTNAME=${OUTNAME}.tgz
else
    cp ${MYNAME} ${OUTPATH}${OUTNAME}
fi

svn add ${OUTNAME}
svn ci ${OUTNAME} -m "build by : "`echo ${BUILD_TAG}` --username daizhenyu --password daizhenyu --no-auth-cache --non-interactive

#to svn for jenkins sync out
OUTPATH=${WORKSPACE}/jenkins_release/quants/file/
cp ${OUTNAME} ${OUTPATH}
cd ${OUTPATH}
svn add ${OUTNAME}
svn ci ${OUTNAME} -m "build by : "`echo ${BUILD_TAG}` --username quant --password 10jqka --no-auth-cache --non-interactive
