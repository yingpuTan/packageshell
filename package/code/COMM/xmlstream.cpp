  // XMLStream.cpp: implementation of the CXMLStream class.
//
//////////////////////////////////////////////////////////////////////
#include "stdafx.h"
#include "xmlstream.h"

#ifdef _DEBUG
//#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

xml_stream::xml_stream()
{
	_cur_buffer = NULL;
	_buffer 	= NULL;
	_notify 	= NULL;
	_length 	= 0;
}

xml_stream::~xml_stream()
{
	empty_buffer();
}

XML_Error 
xml_stream::parse(char* pdata, int len)
{
	if(pdata == NULL || len <= 0)
		return XML_ERROR_NO_ELEMENTS;
	
	copy_buffer(pdata, len);
	_cur_target.empty();

	key_type type;
	XML_Error ret = XML_ERROR_NONE;
	while(_length > 0)
	{
		//搜索任意一个标志
		type = find_tag();
		
		if(type == KT_NONE)
			break;
		else
		{
			ret = handle(type);
			if(ret != XML_ERROR_NONE)
				break;
		}
	}
#ifdef _KEY_STACK
	if (ret == XML_ERROR_NONE && (!is_tag_stack_empty() || !is_key_stack_empty()))
		ret = XML_ERROR_TAG_MISMATCH;
#else
	if (ret == XML_ERROR_NONE && !is_tag_stack_empty())
#endif
		ret = XML_ERROR_TAG_MISMATCH;
	return ret;
}

void
xml_stream::copy_buffer(char* data, int len)
{
	empty_buffer();

	_buffer = new char[len];
	memcpy(_buffer, data, len);

	_length = len;
	_cur_buffer = _buffer;
}

void
xml_stream::empty_buffer()
{
	if(_buffer != NULL)
		delete[] _buffer;

	_length = 0;
	_cur_buffer = NULL;
	_buffer = NULL;
}

int 
xml_stream::remove_space(char*& data, int& len)
{
	if(len <= 0)
		return 0;

	int count = 0;
	for(; len > 0; len--, data ++)
	{
		if(*data  != '\t' &&
			*data != '\r' &&
			*data != '\n' &&
			*data != '\0' &&
			*data != 0x20)
			break;

		count ++;
	}
	return count;
}

bool 
xml_stream::compare(const char* str1, int len1, const char* str2, int len2)
{
	if(len2 <= 0 || len1 < len2)
		return false;

	while(len2-- > 0)
	{
		if(*str1 ++ != *str2 ++)
			return false;
	}

	return true;
}

key_type
xml_stream::find_tag()
{	
	key_type ret = KT_NONE;

	for(; _length > 0; _length--, _cur_buffer ++)
	{		
		if(compare(_cur_buffer, _length, "<?", 2))
			ret = KT_LEFTDECL;
		else if(compare(_cur_buffer, _length, "</", 2))
			ret = KT_RIGHTTAG1;
		else if(compare(_cur_buffer, _length, "<!--", 4))
			ret = KT_NOTE;
		else if(compare(_cur_buffer, _length, "<![CDATA[", 9))
			ret = KT_DATA_BEGIN;
		else if (compare(_cur_buffer, _length, "<!DOCTYPE", 9))
			ret = KT_DOCTYPE;
		else if (compare(_cur_buffer, _length, "<!ELEMENT", 9))
			ret = KT_ELEMENT;
		else if(compare(_cur_buffer, _length, "<", 1))
			ret = KT_LEFTTAG;
		else if(compare(_cur_buffer, _length, "/>", 2))
			ret = KT_RIGHTTAG2;
		else if(compare(_cur_buffer, _length, "?>", 2))
			ret = KT_RIGHTDECL;
		else if(compare(_cur_buffer, _length, ">", 1))
			ret = KT_TAGEND;
		else if(compare(_cur_buffer, _length, "-->", 3))
			ret = KT_NOTE_END;
		else if(compare(_cur_buffer, _length, "]]>", 3))
			ret = KT_DATA_END;


		//如果是数据段，那么忽略其他的控制字符
		if(_cur_target.type == TT_DATA && ret != KT_DATA_END)
		{
			ret = KT_NONE;
			continue;
		}

		if(ret != KT_NONE)
			break;
	}

	return ret;
}

int 
xml_stream::get_key_len(key_type type)
{
	switch(type)
	{
		case KT_NONE:
			return 0;

		case KT_LEFTTAG:
		case KT_TAGEND:
			return 1;

		case KT_LEFTDECL:
		case KT_RIGHTTAG1:
		case KT_RIGHTTAG2:
		case KT_RIGHTDECL:		
			return 2;
			
		case KT_NOTE:
			return 4;

		case KT_NOTE_END:
			return 3;

		case KT_DATA_BEGIN:
			return 9;

		case KT_DATA_END:
			return 3;
		case KT_DOCTYPE:
			return 9;
		case KT_ELEMENT:
			return 9;
	}
	return 0;
}

XML_Error 
xml_stream::handle(key_type type)
{
	XML_Error ret = XML_ERROR_NONE;
#ifdef _KEY_STACK
	if (_cur_target.pdata != NULL)
	{
		_cur_target.len = _cur_buffer - _cur_target.pdata;
		_cur_target.pdata[_cur_target.len] = '\0';
		if(_cur_target.type == TT_VALUE)
			ret = empty_cur_target();
	}

	key_type last_type = get_last_keytype();
	switch(type)
	{
	case KT_LEFTTAG:
		push_key_type(type);		
		_cur_target.type	= TT_TAG_LEFT;
		_cur_target.pdata	= _cur_buffer + get_key_len(type);
		push_tag(_cur_target.pdata);
		break;
	case KT_LEFTDECL:
		push_key_type(type);
		_cur_target.type	= TT_TAG_LEFT;
		_cur_target.pdata	= _cur_buffer + get_key_len(type);
		break;
	case KT_RIGHTTAG1:
		push_key_type(type);
		_cur_target.type	= TT_TAG_RIGHT;
		_cur_target.pdata	= _cur_buffer + get_key_len(type);
		break;
	case KT_RIGHTTAG2:
		if (last_type == KT_LEFTTAG)
		{
			_cur_target.type = TT_EMPTY_ELE;
			ret = empty_cur_target();
			pop_key_type();
		}
		else
			ret = XML_ERROR_SYNTAX;
		break;
	case KT_RIGHTDECL:
		if (last_type == KT_LEFTDECL)
		{
			empty_cur_target();
			pop_key_type();
		}
		else
			ret = XML_ERROR_SYNTAX; 
		break;
	case KT_TAGEND:
		{
			switch(last_type)
			{
			case KT_LEFTTAG:
				ret = empty_cur_target();
				_cur_target.type = TT_VALUE;
				pop_key_type();
				break;
			case KT_RIGHTTAG1:
				{
					char* ptag = get_last_tag();
					if (strcmp(ptag, _cur_target.pdata) != 0)
						ret = XML_ERROR_SYNTAX;
					pop_tag();
					ret = empty_cur_target();
					pop_key_type();
					if (!is_tag_stack_empty())
						_cur_target.type = TT_VALUE;
					break;
				}
			case KT_DOCTYPE:
			case KT_ELEMENT:
				ret = empty_cur_target();
				pop_key_type();
				break;
			default:
				ret = XML_ERROR_SYNTAX;
			}
		}
		break;
	case KT_NOTE:
		push_key_type(type);
		_cur_target.type	= TT_NOTE;
		_cur_target.pdata	= _cur_buffer + get_key_len(type);
		break;
	case KT_NOTE_END:
		if (last_type == KT_NOTE)
		{
			pop_key_type();
			empty_cur_target();
		}
		else
			ret = XML_ERROR_SYNTAX;
		break;
	case KT_DATA_BEGIN:
		push_key_type(type);
		_cur_target.type	= TT_DATA;
		_cur_target.pdata	= _cur_buffer + get_key_len(type);		
		break;
	case KT_DATA_END:
		_cur_target.len = _cur_buffer - _cur_target.pdata;
		_cur_target.pdata[_cur_target.len] = '\0';
		if(last_type == KT_DATA_BEGIN)
		{
			pop_key_type();
			_cur_target.type = TT_VALUE;
			empty_cur_target();
		}
		else 
			ret = XML_ERROR_SYNTAX;
		break;
	case KT_DOCTYPE:
		push_key_type(type);
		_cur_target.type	= TT_DOCTYPE;
		_cur_target.pdata	= _cur_buffer + get_key_len(type);
		break;
	case KT_ELEMENT:
		push_key_type(type);
		_cur_target.type	= TT_ELEMENT;
		_cur_target.pdata	= _cur_buffer + get_key_len(type);
		break;
	}

	if (ret == XML_ERROR_NONE)
	{
		_cur_buffer += get_key_len(type);
		_length -= get_key_len(type);
		remove_space(_cur_buffer, _length);

		if(_cur_target.type == TT_VALUE)
			_cur_target.pdata = _cur_buffer;
	}
#else
	if(_cur_target.type == TT_EMPTY || _cur_target.type == TT_VALUE)
	{		
		if(_cur_target.type == TT_VALUE)
		{
			_cur_target.len = _cur_buffer - _cur_target.pdata;
			_cur_target.pdata[_cur_target.len] = '\0';
			ret = empty_cur_target();			
		}

		if(type == KT_LEFTDECL)
		{
			_cur_target.type	= TT_DECL;
			_cur_target.pdata	= _cur_buffer + get_key_len(type);
		}
		else if(type == KT_LEFTTAG)
		{
			_cur_target.type	= TT_TAG_LEFT;
			_cur_target.pdata	= _cur_buffer + get_key_len(type);
			push_tag(_cur_target.pdata);
		}
		else if(type == KT_RIGHTTAG1)
		{
			_cur_target.type	= TT_TAG_RIGHT;
			_cur_target.pdata	= _cur_buffer + get_key_len(type);
		}
		else if(type == KT_NOTE)
		{
			_cur_target.type	= TT_NOTE;
			_cur_target.pdata	= _cur_buffer + get_key_len(type);
		}
		else if(type == KT_DATA_BEGIN)
		{
			_cur_target.type	= TT_DATA;
			_cur_target.pdata	= _cur_buffer + get_key_len(type);
		}
		else if (type == KT_DOCTYPE)
		{
			_cur_target.type	= TT_DOCTYPE;
			_cur_target.pdata	= _cur_buffer + get_key_len(type);
		}
		else if (type == KT_ELEMENT)
		{
			_cur_target.type	= TT_ELEMENT;
			_cur_target.pdata	= _cur_buffer + get_key_len(type);
		}
	}
	else
	{
		_cur_target.len = _cur_buffer - _cur_target.pdata;
		_cur_target.pdata[_cur_target.len] = '\0';

		if(type == KT_RIGHTDECL)
		{					
			if(_cur_target.type == TT_DECL)
				ret = empty_cur_target();
			else
				ret = XML_ERROR_SYNTAX; 		
		}
		else if(type == KT_TAGEND)
		{
			if(_cur_target.type == TT_TAG_LEFT)
			{
				ret = empty_cur_target();
				_cur_target.type	= TT_VALUE; 			
			}
			else if(_cur_target.type == TT_TAG_RIGHT)
			{
				char* ptag = get_last_tag();
				if (strcmp(ptag, _cur_target.pdata) != 0)
					ret = XML_ERROR_TAG_MISMATCH;
				else
				{
					pop_tag();
					ret = empty_cur_target();
					if (!is_tag_stack_empty())
						_cur_target.type = TT_VALUE;
				}
//				ret = empty_cur_target();
			}
			else if (_cur_target.type == TT_DOCTYPE)
			{
				ret = empty_cur_target();
			}
			else if (_cur_target.type == TT_ELEMENT)
			{
				ret = empty_cur_target();
			}
			else
				ret = XML_ERROR_SYNTAX;
		}
		else if(type == KT_NOTE_END)
		{
			if(_cur_target.type == TT_NOTE)
			{
				empty_cur_target();
			}
			else
				ret = XML_ERROR_SYNTAX;
		}
		else if(type == KT_RIGHTTAG2)
		{
			if(_cur_target.type == TT_TAG_LEFT)
			{
				_cur_target.type = TT_EMPTY_ELE;
				ret = empty_cur_target();
				pop_tag();
			}
			else
				ret = XML_ERROR_SYNTAX;
		}
		else if(type == KT_DATA_END)
		{
			if(_cur_target.type == TT_DATA)
			{
				_cur_target.type = TT_VALUE;
				empty_cur_target();
			}
			else 
				ret = XML_ERROR_SYNTAX;
		}
	}

	_cur_buffer += get_key_len(type);
	_length -= get_key_len(type);
	remove_space(_cur_buffer, _length);

	if(_cur_target.type == TT_VALUE)
		_cur_target.pdata = _cur_buffer;
#endif
	return ret;
}

XML_Error
xml_stream::empty_cur_target()
{
	XML_Error ret = XML_ERROR_NONE;

/*	#if defined(_DEBUG)
		if(_cur_target.pdata != NULL && _cur_target.len > 0 && _cur_target.len < 256)
		{
			CString strText = CString(_cur_target.pdata, _cur_target.len);
			TRACE(_T("%d  %s\n"), _cur_target.type, strText);
		}
		
	#endif
*/

	if(_notify != NULL && _cur_target.len > 0)
	{
		char* name = _cur_target.pdata;
		int   attr_count = 0;

		if(_cur_target.type != TT_VALUE)
			seperate_name(_cur_target.pdata, _cur_target.len,
				name, attr_count);

		if(_cur_target.type == TT_DECL)
			ret = _notify->startDocument(name, _attrs, attr_count);
		else if(_cur_target.type == TT_TAG_LEFT)
			ret = _notify->startElement(name, _attrs, attr_count);
		else if(_cur_target.type == TT_TAG_RIGHT)
			ret = _notify->endElement(name);
		else if(_cur_target.type == TT_VALUE)
			ret = _notify->characterHandler(_cur_target.pdata);
		else if(_cur_target.type == TT_EMPTY_ELE)
		{
			ret = _notify->startElement(name, _attrs, attr_count);

			if(ret == XML_ERROR_NONE)
				_notify->endElement(name);
		}
	}
		
	_cur_target.empty();

	return ret;
}

void 
xml_stream::seperate_name(char* data, int len, char*& name, int& attrcount)
{
	int attr_index = -1;
	name = data;
	char popchar = '\0';
	while(len > 0)
	{
		if(popchar == '\0' && *data == 0x20)
		{
			*data = '\0';
			remove_space(data, len);
			_attrs[(1 + attr_index) * 2] = data;
		}
		else if(popchar == '\0' && *data == '=')
		{
			attr_index ++;
			*data = '\0';
			remove_space(data, len);
			if(*data == '\'' || *data == '\"')
			{
				popchar = *data;
				_attrs[attr_index * 2 + 1] = data + 1;
				//data++;	len--;
			}
			else
				_attrs[attr_index * 2 + 1] = data;
		}
		else if((*data == '\'' || *data == '\"') && *data == popchar)
		{
			popchar = '\0';
			*data = '\0';
		}

		data++; len--;

		if(attr_index * 2 >= SUPPORT_MAX_ATTR)
		{
			attr_index--;
			break;
		}
	}
	attrcount = attr_index + 1;
	return;
}

#ifdef _KEY_STACK
key_type
xml_stream::get_last_keytype()
{
	if (_key_stack.size() > 0)
		return _key_stack.top();
	else
		return KT_NONE;
}

void
xml_stream::push_key_type(key_type type)
{
	_key_stack.push(type);
}

void
xml_stream::pop_key_type()
{
	if (_key_stack.size() > 0)
		_key_stack.pop();
}
bool
xml_stream::is_key_stack_empty()
{
	return _key_stack.size() == 0;
}
#endif

char*
xml_stream::get_last_tag()
{
	if (_tag_stack.size() > 0)
		return _tag_stack.top();
	return NULL;
}

void
xml_stream::push_tag(char* tag)
{
	_tag_stack.push(tag);
}

void
xml_stream::pop_tag()
{
	_tag_stack.pop();
}

bool
xml_stream::is_tag_stack_empty()
{
	return _tag_stack.size() == 0;
}