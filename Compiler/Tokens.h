#pragma once
#include "classes.h"
#include <string>
#include <generator>
#include <variant>
#include <vector>
#include <span>
#include <ranges>


class SourceLocation
{
	std::uint32_t m_line;
	std::uint32_t m_column;
	std::uint32_t m_offset;

public:
	static SourceLocation Zero()
	{
		return {};
	}
	SourceLocation WithChars(std::uint32_t columnoffset) const
	{
		auto copy = *this;
		copy.m_column += columnoffset;
		copy.m_offset += columnoffset;		
		return copy;
	}
	SourceLocation WithNewLine() const
	{
		auto copy = *this;
		copy.m_column = 0;
		copy.m_line++;
		copy.m_offset++;
		return copy;
	}
};

class OpenList final
{
public:
	SourceLocation m_location;

	std::wstring ToString() const
	{
		return L"[";
	}
};
class CloseList final
{
public:
	SourceLocation m_location;
	
	std::wstring ToString() const
	{
		return L"]";
	}
};
class OpenBlock final
{
public:
	SourceLocation m_location;
	
	std::wstring ToString() const
	{
		return L"{";
	}
};
class CloseBlock final
{
public:
	SourceLocation m_location;
	std::wstring ToString() const
	{
		return L"}";
	}
};
class OpenTuple final
{
public:
	SourceLocation m_location;
	std::wstring ToString() const
	{
		return L"(";
	}
};
class CloseTuple final
{
public:
	SourceLocation m_location;
	std::wstring ToString() const
	{
		return L")";
	}
};

class OperatorDot final
{
public:
	SourceLocation m_location;
	std::wstring ToString() const
	{
		return L".";
	}
};
class OperatorAccess final
{
public:
	SourceLocation m_location;
	std::wstring ToString() const
	{
		return L"::";
	}
};
class OperatorImpl final
{
public:
	SourceLocation m_location;
	std::wstring ToString() const
	{
		return L"=>";
	}
};
class OperatorMaybe final
{
public:
	SourceLocation m_location;
	std::wstring ToString() const
	{
		return L"maybe";
	}
};
class OperatorEval final
{
public:
	SourceLocation m_location;
	std::wstring ToString() const
	{
		return L"eval";
	}
};
class OperatorAssign final
{
public:
	SourceLocation m_location;
	std::wstring ToString() const
	{
		return L"=";
	}
};
class OperatorTrash final
{
public:
	SourceLocation m_location;
	std::wstring ToString() const
	{
		return L"trash";
	}
};

class OperatorWith final
{
public:
	SourceLocation m_location;
	std::wstring ToString() const
	{
		return L"with";
	}
};

using TOperatorBaseType = xtd::OneOf<OperatorDot,OperatorAccess,OperatorImpl,OperatorMaybe,OperatorEval,OperatorWith,OperatorAssign,OperatorTrash>;
class Operator final : public TOperatorBaseType
{
public:
	TOperatorBaseType::OneOf;
	std::wstring ToString() const
	{
		return Invoke([](const auto& t) {return t.ToString(); });
	}
};

class Name final : public std::wstring
{
public:
	SourceLocation m_location;
	
	std::wstring ToString() const
	{
		return *this;
	}
};
class EndStatemnet final
{
public:
	SourceLocation m_location;
	std::wstring ToString() const
	{
		return L";";
	}
};
class Separator final
{
public:
	SourceLocation m_location;
	std::wstring ToString() const
	{
		return L",";
	}
};
class If final
{
public:
	SourceLocation m_location;
	std::wstring ToString() const
	{
		return L"if";
	}
};
class Eof final
{
public:
	SourceLocation m_location;
	std::wstring ToString() const
	{
		return L"";
	}
};
class OpenDependent final
{
public:
	SourceLocation m_location;
	std::wstring ToString() const
	{
		return L"<";
	}
};
class CloseDependent final
{
public:
	SourceLocation m_location;
	std::wstring ToString() const
	{
		return L">";
	}
};
class NewLine final
{
public:
	SourceLocation m_location;
	std::wstring ToString() const
	{
		return L"\r\n";
	}
};
class OpenRangeComment final
{
public:
	SourceLocation m_location;
	std::wstring ToString() const
	{
		return L"//*";
	}
};
class CloseRangeComment final
{
public:
	SourceLocation m_location;
	std::wstring ToString() const
	{
		return L"*//";
	}
};
class StartLineComment final
{
public:
	SourceLocation m_location;
	std::wstring ToString() const
	{
		return L"/*";
	}
};
class Trash final
{
public:
	wchar_t m_trash;
	SourceLocation m_location;
	std::wstring ToString() const
	{
		return (std::wstring(L"<") + m_trash) + L">";
	}
};
class Numeric final
{
	std::wstring ToString() const
	{
		return L"number";
	}
};
class String final
{
	std::wstring ToString() const
	{
		return L"string";
	}
};

class CCharacterSpan
{
	std::wstring_view m_span;
public:
	explicit CCharacterSpan(std::span<const wchar_t> span)
		: m_span(span)
	{
	}

	bool ReadFixed(std::span<const wchar_t> text)
	{
		if (m_span.starts_with(std::wstring_view(text.data(), text.size())))
		{
			m_span = m_span.substr(text.size());
			return true;
		}
		return false;
	}	
	bool ReadFixed(const wchar_t text)
	{
		if (m_span.starts_with(text))
		{
			m_span = m_span.substr(1);
			return true;
		}
		return false;
	}

	std::span<const wchar_t> ReadWhileAnyOf(std::span<const wchar_t> anyOf)
	{
		return std::span<const wchar_t>(m_span.substr(0, std::invoke([&]
			{
				int i = 0;

			start:
				for (const auto ch : anyOf)
				{
					if (m_span.starts_with(ch))
					{
						i++;
						m_span = m_span.substr(1);
						goto start;
					}
				}

				return i;

			})));

	}
	std::span<const wchar_t> ReadWhileInRanges(std::tuple<int,int> a, std::tuple<int,int> b, std::tuple<int,int> c, std::tuple<int,int> d)
	{
		return std::span<const wchar_t>(m_span.substr(0, std::invoke([&]
			{
				int i = 0;

			start:
				if(not m_span.empty() and m_span[0] >= std::get<0>(a) and m_span[0] <= std::get<1>(a))
				{
					i++;
					m_span = m_span.substr(1);
					goto start;
				}
				if(not m_span.empty() and m_span[0] >= std::get<0>(b) and m_span[0] <= std::get<1>(b))
				{
					i++;
					m_span = m_span.substr(1);
					goto start;
				}
				if(not m_span.empty() and m_span[0] >= std::get<0>(c) and m_span[0] <= std::get<1>(c))
				{
					i++;
					m_span = m_span.substr(1);
					goto start;
				}
				if(not m_span.empty() and m_span[0] >= std::get<0>(d) and m_span[0] <= std::get<1>(d))
				{
					i++;
					m_span = m_span.substr(1);
					goto start;
				}

				return i;

			})));
	}

	wchar_t DropOne()
	{
		auto last = m_span[0];
		m_span = m_span.substr(1);
		return last;
	}

	auto GetSavePoint()
	{
		return m_span;
	}

	void RestoreSavePoint(std::wstring_view span)
	{
		m_span = span;
	}

};

using TTokenBase =
xtd::OneOf<If,Operator, OpenList, CloseList, OpenBlock, CloseBlock, OpenTuple, CloseTuple, Name, EndStatemnet, Separator, OpenDependent, CloseDependent, Eof, Trash, OpenRangeComment, CloseRangeComment, StartLineComment, NewLine>;

class Token final : public TTokenBase
{
	public:
	using TTokenBase::OneOf;

	bool IsSemantic() const
	{
		return this->Is<xtd::TypeCollection<Operator,OpenList,OpenBlock,CloseBlock,OpenTuple,CloseTuple,Name,EndStatemnet,Separator,OpenDependent,CloseDependent,If>>();
	}
	
	std::wstring ToString() const
	{
		return Invoke([](const auto& token) {return token.ToString(); });
	}
	
};

class Tokens final
{
public:
	Tokens() = delete;


	static std::generator<Token> Tokenize(CCharacterSpan span);
	
	static std::vector<Token> TokenizeImmediate(std::wstring_view);
	
	static std::generator<Token> Simplify(std::generator<Token>);
	static std::generator<Token> GenerateFromSource(std::wstring_view text);

	static std::wstring ToString(std::wstring_view source);
	static std::wstring ToString(std::span<Token> source);
};



