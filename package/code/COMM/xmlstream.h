// XMLStream.h: interface for the CXMLStream class.
//
//////////////////////////////////////////////////////////////////////
/********************************************************************
	created:	2003/11/03 23:37
	filename:	xmlstream.h
	file ext:	h
	author: 	jian.WANG
	
	purpose:	C++实现的SAX风格的XML解析器，主要目的是提供一个简单的可用
				xml解析，实现基本的xml读取任务

	modify:
				2003-12-09
				1.	bug: 如果xml文件含有DTD段解析错误.
				2.	bug: 如果property的值含有空格会出错
				3.	支持对<p>value1<font>value2</font>value3</p>中value3的读取

				2004－3－14
				1.	 对于元素属性的支持以前只能有12个，现在根据宏SUPPORT_MAX_ATTR来确定，
					 个数为SUPPORT_MAX_ATTR值的一半
*********************************************************************/

#if !defined(XML_STREAM__H)
#define XML_STREAM__H

//解析错误定义
enum XML_Error {
  XML_ERROR_NONE,
  XML_ERROR_NO_MEMORY,
  XML_ERROR_SYNTAX,
  XML_ERROR_NO_ELEMENTS,
  XML_ERROR_INVALID_TOKEN,
  XML_ERROR_UNCLOSED_TOKEN,
  XML_ERROR_PARTIAL_CHAR,
  XML_ERROR_TAG_MISMATCH,
  XML_ERROR_DUPLICATE_ATTRIBUTE,
  XML_ERROR_JUNK_AFTER_DOC_ELEMENT,
  XML_ERROR_PARAM_ENTITY_REF,
  XML_ERROR_UNDEFINED_ENTITY,
  XML_ERROR_RECURSIVE_ENTITY_REF,
  XML_ERROR_ASYNC_ENTITY,
  XML_ERROR_BAD_CHAR_REF,
  XML_ERROR_BINARY_ENTITY_REF,
  XML_ERROR_ATTRIBUTE_EXTERNAL_ENTITY_REF,
  XML_ERROR_MISPLACED_XML_PI,
  XML_ERROR_UNKNOWN_ENCODING,
  XML_ERROR_INCORRECT_ENCODING,
  XML_ERROR_UNCLOSED_CDATA_SECTION,
  XML_ERROR_EXTERNAL_ENTITY_HANDLING,
  XML_ERROR_NOT_STANDALONE,
  XML_ERROR_UNEXPECTED_STATE,
  XML_ERROR_ENTITY_DECLARED_IN_PE,
  XML_ERROR_FEATURE_REQUIRES_XML_DTD,
  XML_ERROR_CANT_CHANGE_FEATURE_ONCE_PARSING,
  XML_ERROR_UNBOUND_PREFIX
};

enum  key_type
{
	KT_NONE,
	KT_LEFTTAG, 	// <
	KT_LEFTDECL,	// <?
	KT_RIGHTTAG1,	// </
	KT_RIGHTTAG2,	// />
	KT_RIGHTDECL,	// ?>
	KT_TAGEND,		// >
	KT_NOTE,		// <!--
	KT_NOTE_END,	// -->	don't include --->
	KT_DATA_BEGIN,	// <![CDATA[
	KT_DATA_END,	// ]]>
	KT_DOCTYPE, 	// <!DOCTYPE
	KT_ELEMENT, 	// <!ELEMENT
};

enum  Target_TYPE
{
	TT_EMPTY,			//
	TT_DECL,			//<?***?> 声明
	TT_TAG_LEFT,		//<***> tag开始
	TT_TAG_RIGHT,		//</***> tag结束
	TT_VALUE,			//<tab>***</tag>
	TT_NOTE,			//<!--***-->
	TT_EMPTY_ELE,		//<****/>	空元素
	TT_DATA,			//<![CDATA[******]]> 不被转义的数据
	TT_DOCTYPE, 		//<!DOCTYPE ***>
	TT_ELEMENT, 		//<!ELEMENT ***(***)>
};

//用来保存当前搜索内容
typedef struct _target
{
	enum Target_TYPE  type;
	char*			  pdata;
	int 			  len;

	_target()
	{
		empty();
	}

	void empty()
	{
		type  = TT_EMPTY;
		pdata = NULL;
		len   = 0;
	}
}target;

#define  SUPPORT_MAX_ATTR		512 //支持单个最大的属性数量
class xml_parse
{
public:
	virtual XML_Error startDocument(char* pname, char** attrs, int count) = 0;
	virtual XML_Error startElement(char* pname, char** attrs, int count) = 0;
	virtual XML_Error characterHandler(char* data) = 0;
	virtual XML_Error endElement(char* pname)	= 0;
};
#include <stack>

#ifdef _KEY_STACK
typedef std::stack<key_type> target_stack;
#endif
typedef std::stack<char*> tag_stack;
class xml_stream  
{
public:
	xml_stream();
	virtual ~xml_stream();

	void  set_notify(xml_parse* notify) {_notify = notify;}
	XML_Error parse(char* pdata, int len);
	
protected:
	int remove_space(char*& data, int& len);	//去掉非ancii字符
	key_type find_tag();					//搜索标志，返回偏移量
	int get_key_len(key_type type);
	XML_Error handle(key_type type);
	XML_Error  empty_cur_target();
	void copy_buffer(char* data, int len);
	void empty_buffer();
	void seperate_name(char* data, int len,
				char*& name, int& attrcount);
#ifdef _KEY_STACK
	key_type get_last_keytype();
	void	push_key_type(key_type type);
	void	pop_key_type();
	bool	is_key_stack_empty();
#endif
	char*	get_last_tag();
	void	push_tag(char* tag);
	void	pop_tag();
	bool	is_tag_stack_empty();

	//比较两个字符串开始的len2长度部分是否相同
	bool compare(const char* str1, int len1, const char* str2, int len2);
protected:
	xml_parse*	_notify;
	char*		_cur_buffer;	//当前数据指针
	char*		_buffer;		//复制过来的数据
	int 		_length;		//数据长度
	target		_cur_target;	//当前搜索内容
#ifdef _KEY_STACK
	target_stack	_key_stack; // 标记列表
#endif
	tag_stack		_tag_stack; // 标签列表
	char*			_attrs[SUPPORT_MAX_ATTR];
};

#endif // !defined(XML_STREAM__H)
