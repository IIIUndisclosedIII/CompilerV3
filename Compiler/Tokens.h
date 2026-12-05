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
};
class CloseList final
{
public:
	SourceLocation m_location;
};
class OpenBlock final
{
public:
	SourceLocation m_location;
};
class CloseBlock final
{
public:
	SourceLocation m_location;
};
class OpenTuple final
{
public:
	SourceLocation m_location;
};
class CloseTuple final
{
public:
	SourceLocation m_location;
};

class OperatorDot final
{
public:
	SourceLocation m_location;
};
class OperatorAccess final
{
public:
	SourceLocation m_location;
};
class OperatorImpl final
{
public:
	SourceLocation m_location;
};
class OperatorMaybe final
{
public:
	SourceLocation m_location;
};
class OperatorEval final
{
public:
	SourceLocation m_location;
};
class OperatorAssign final
{
public:
	SourceLocation m_location;
};
class OperatorTrash final
{
public:
	SourceLocation m_location;
};

class OperatorWith final
{
public:
	SourceLocation m_location;
};

using TOperatorBaseType = std::OneOf<OperatorDot,OperatorAccess,OperatorImpl,OperatorMaybe,OperatorEval,OperatorWith,OperatorAssign,OperatorTrash>;
class Operator final : public TOperatorBaseType
{
public:
	TOperatorBaseType::OneOf;
};

class Name final : public std::wstring
{
public:
	SourceLocation m_location;
};
class EndStatemnet final
{
public:
	SourceLocation m_location;
};
class Separator final
{
public:
	SourceLocation m_location;
};
class If final
{
public:
	SourceLocation m_location;
};
class Eof final
{
public:
	SourceLocation m_location;
};
class OpenDependent final
{
public:
	SourceLocation m_location;
};
class CloseDependent final
{
public:
	SourceLocation m_location;
};
class NewLine final
{
public:
	SourceLocation m_location;
};
class OpenRangeComment final
{
public:
	SourceLocation m_location;
};
class CloseRangeComment final
{
public:
	SourceLocation m_location;
};
class StartLineComment final
{
public:
	SourceLocation m_location;
};
class Trash final
{
public:
	wchar_t m_trash;
	SourceLocation m_location;
};

class Numeric final
{

};

class String final
{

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
std::OneOf<If,Operator, OpenList, CloseList, OpenBlock, CloseBlock, OpenTuple, CloseTuple, Name, EndStatemnet, Separator, OpenDependent, CloseDependent, Eof, Trash, OpenRangeComment, CloseRangeComment, StartLineComment, NewLine>;

class Token final : public TTokenBase
{
	public:
	using TTokenBase::OneOf;

	bool IsSemantic() const
	{
		return this->Is<std::TypeCollection<Operator,OpenList,OpenBlock,CloseBlock,OpenTuple,CloseTuple,Name,EndStatemnet,Separator,OpenDependent,CloseDependent,If>>();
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
	static std::wstring ToString(Token token)
	{
		if (const auto name = token.As<Name>())
			return std::wstring(L"Name<") + *name + std::wstring(L">");

		if (token.As<OpenTuple>())
			return L"<(>";

		if (token.As<If>())
			return L"<if>";

		if (token.As<CloseTuple>())
			return L"<)>";

		if (token.As<OpenList>())
			return L"<[>";

		if (token.As<CloseList>())
			return L"<]>";

		if (token.As<OpenBlock>())
			return L"<{>";

		if (token.As<CloseBlock>())
			return L"<}>";
		
		if (token.As<CloseRangeComment>())
			return L"<*//>";

		if (token.As<OpenRangeComment>())
			return L"<//*>";

		if (token.As<StartLineComment>())
			return L"<//->";

		if (token.As<Separator>())
			return L"<,>";
		
		if (token.As<EndStatemnet>())
			return L"<;>";
		
		if (token.As<OpenDependent>())
			return L"<<>";
		
		if (token.As<CloseDependent>())
			return L"<<>";
		
		if (token.As<Trash>())
			return std::wstring(L"Trash<") + token.As<Trash>()->m_trash + L">";

		if (token.As<NewLine>())
			return L"\r\n";

		if (token.As<Eof>())
			return L"";

		throw std::exception();
	}
	static std::wstring ToString(std::wstring_view source);
	static std::wstring ToString(std::span<Token> source);
};



