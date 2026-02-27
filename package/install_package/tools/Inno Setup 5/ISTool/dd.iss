[_ISToolDownload]
Source: bvxc; DestDir: {app}; DestName: vxc
[Code]
// 由 ISTool 生成的函数
function NextButtonClick(CurPage: Integer): Boolean;
begin
	Result := istool_download(CurPage);
end;
