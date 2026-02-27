#!/bin/sh

#可修改，函数名勿改
#设置LANG变量，根据程序实际使用的编码修改
setLANG()
{
	LANG=zh_CN.GB2312
	echo $LANG
}

#可修改，函数名勿改
#程序安装步骤，需接入方实现，也可以调用自己需要的脚本
#需判断是否安装成功，如果成功，请给flg赋值0：flg=0；若失败则不需要赋值。flg用于将执行结果上报给发布平台。
installProduct()
{
	#TODO：程序安装在此实现
	#安装成功需给flg赋值0！很重要！
	#flg=0
	mv release.tar /var/www/html/sp/znjy/
	cd /var/www/html/sp/znjy/
	tar -xf release.tar
	rm -rf release.tar

	autoupdate_pack="AutoUpdate.tar"
	if [[ -f "$autoupdate_pack" ]]; then
		mv $autoupdate_pack /var/www/html/sp/znjy/sjb/
	fi

	update_pack=`ls | grep *.tar`
	install_exe=`ls | grep *.exe`

	mv $update_pack /var/www/html/sp/znjy/sjb/
	mv $install_exe /var/www/html/sp/znjy/azb/

	cd /var/www/html/sp/znjy/sjb/

	if [[ -f "$autoupdate_pack" ]]; then
		tar -xf $autoupdate_pack
		rm -rf $autoupdate_pack
	fi

	tar_path=${update_pack%.*}
	mkdir $tar_path

	tar -xf $update_pack -C $tar_path
	rm -rf $update_pack

	flg=0

	exit 0
}


#请勿修改！！！！
#根据installProduct中的flg，判断本次安装成功还是失败，并将结果上报给发布平台。
reportResult()
{
	taskid=$2
	server=`grep 'server=' /etc/puppet/puppet.conf  | awk -F '=' '{print $2}'`
	if [[ $1 -ne 0 ]];then
		if [[ -n "$taskid" ]];then
			result=$(curl http://"${server}":8080/interface/leaf_changeStatus.php -d " taskid=${taskid}&issuccess=3")
		else
			echo "the taskid is empty, does not report result"
		fi
		echo "install failure"
	else
		if [[ -n "$taskid" ]];then
			result=$(curl http://"${server}":8080/interface/leaf_changeStatus.php -d " taskid=${taskid}&issuccess=2")
		else
			echo "the taskid is empty, does not report result"
		fi
		echo "install success"
	fi

	echo $result
	sleep 2s
}

#################################################################
#            以下步骤请勿修改！！！！                           #
#            步骤一：设置LANG变量                               #
#            步骤二：installProduct执行结果标志：1失败，0成功   #
#            步骤三：执行installProduct                         #
#            步骤四：将安装结果上报给发布平台                   #
#################################################################
echo "-----Begin install  $(date "+%Y-%m-%d %H:%M:%S")-------"
setLANG
flg=1
installProductScriptPath=$(cd "$(dirname "$0")";pwd)
cd $installProductScriptPath
installProduct
reportResult $flg $1
echo "-----End install  $(date "+%Y-%m-%d %H:%M:%S")-------"
