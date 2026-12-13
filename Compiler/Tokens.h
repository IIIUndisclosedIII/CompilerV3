#pragma once
#include "classes.h"
#include <string>
#include <generator>
#include <variant>
#include <vector>
#include <span>
#include <ranges>
#include "Errors.h"
#include "tools.h"

class OpenList final
{
public:
	xtd::SourceLocation m_location;

	std::wstring ToString() const
	{
		return L"[";
	}

	std::tuple<int, int> GetSourceRange() const
	{
		return std::tuple{ m_location.GetOffset(), m_location.GetOffset() + 1 };
	}

};
class CloseList final
{
public:
	xtd::SourceLocation m_location;
	
	std::wstring ToString() const
	{
		return L"]";
	}

	std::tuple<int, int> GetSourceRange() const
	{
		return std::tuple{ m_location.GetOffset(), m_location.GetOffset() + 1 };
	}

};
class OpenBlock final
{
public:
	xtd::SourceLocation m_location;
	
	std::wstring ToString() const
	{
		return L"{";
	}

	std::tuple<int, int> GetSourceRange() const
	{
		return std::tuple{ m_location.GetOffset(), m_location.GetOffset() + 1 };
	}
};
class CloseBlock final
{
public:
	xtd::SourceLocation m_location;
	std::wstring ToString() const
	{
		return L"}";
	}
	std::tuple<int, int> GetSourceRange() const
	{
		return std::tuple{ m_location.GetOffset(), m_location.GetOffset() + 1 };
	}
};
class OpenTuple final
{
public:
	xtd::SourceLocation m_location;
	std::wstring ToString() const
	{
		return L"(";
	}

	std::tuple<int, int> GetSourceRange() const
	{
		return std::tuple{ m_location.GetOffset(), m_location.GetOffset() + 1 };
	}
};
class CloseTuple final
{
public:
	xtd::SourceLocation m_location;
	std::wstring ToString() const
	{
		return L")";
	}

	std::tuple<int, int> GetSourceRange() const
	{
		return std::tuple{ m_location.GetOffset(), m_location.GetOffset() + 1 };
	}
};

class OperatorDot final
{
public:
	xtd::SourceLocation m_location;
	std::wstring ToString() const
	{
		return L".";
	}

	std::tuple<int, int> GetSourceRange() const
	{
		return std::tuple{ m_location.GetOffset(), m_location.GetOffset() + 1 };
	}
};
class OperatorAccess final
{
public:
	xtd::SourceLocation m_location;
	std::wstring ToString() const
	{
		return L"::";
	}

	std::tuple<int, int> GetSourceRange() const
	{
		return std::tuple{ m_location.GetOffset(), m_location.GetOffset() + 2 };
	}
};
class OperatorImpl final
{
public:
	xtd::SourceLocation m_location;
	std::wstring ToString() const
	{
		return L"=>";
	}

	std::tuple<int, int> GetSourceRange() const
	{
		return std::tuple{ m_location.GetOffset(), m_location.GetOffset() + 2 };
	}
};
class OperatorMaybe final
{
public:
	xtd::SourceLocation m_location;

	std::wstring ToString() const
	{
		return L"maybe";
	}

	std::tuple<int, int> GetSourceRange() const
	{
		return std::tuple{ m_location.GetOffset(), m_location.GetOffset() + 5 };
	}
};
class OperatorEval final
{
public:
	xtd::SourceLocation m_location;
	std::wstring ToString() const
	{
		return L"eval";
	}

	std::tuple<int, int> GetSourceRange() const
	{
		return std::tuple{ m_location.GetOffset(), m_location.GetOffset() + 4 };
	}
};
class OperatorAssign final
{
public:
	xtd::SourceLocation m_location;
	std::wstring ToString() const
	{
		return L"=";
	}

	std::tuple<int, int> GetSourceRange() const
	{
		return std::tuple{ m_location.GetOffset(), m_location.GetOffset() + 1 };
	}
};
class OperatorTrash final
{
public:
	xtd::SourceLocation m_location;
	std::wstring ToString() const
	{
		return L"trash";
	}

	std::tuple<int, int> GetSourceRange() const
	{
		return std::tuple{ m_location.GetOffset(), m_location.GetOffset() + 5 };
	}
};

class OperatorWith final
{
public:
	xtd::SourceLocation m_location;
	std::wstring ToString() const
	{
		return L"with";
	}

	std::tuple<int, int> GetSourceRange() const
	{
		return std::tuple{ m_location.GetOffset(), m_location.GetOffset() + 4 };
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

	std::tuple<int, int> GetSourceRange() const
	{
		return Invoke([](const auto& p) {return p.GetSourceRange(); });
	}
};

class Name final : public std::wstring
{
public:
	xtd::SourceLocation m_location;
	
	std::wstring ToString() const
	{
		return *this;
	}

	std::tuple<int, int> GetSourceRange() const
	{
		return std::tuple{ m_location.GetOffset(), m_location.GetOffset() + this->size()};
	}
};
class EndStatemnet final
{
public:
	xtd::SourceLocation m_location;
	std::wstring ToString() const
	{
		return L";";
	}

	std::tuple<int, int> GetSourceRange() const
	{
		return std::tuple{ m_location.GetOffset(), m_location.GetOffset() + 1 };
	}
};
class Separator final
{
public:
	xtd::SourceLocation m_location;
	std::wstring ToString() const
	{
		return L",";
	}
	std::tuple<int, int> GetSourceRange() const
	{
		return std::tuple{ m_location.GetOffset(), m_location.GetOffset() + 1 };
	}
};
class If final
{
public:
	xtd::SourceLocation m_location;
	std::wstring ToString() const
	{
		return L"if";
	}
	std::tuple<int, int> GetSourceRange() const
	{
		return std::tuple{ m_location.GetOffset(), m_location.GetOffset() + 2 };
	}
};
class Eof final
{
public:
	xtd::SourceLocation m_location;
	std::wstring ToString() const
	{
		return L"";
	}

	std::tuple<int, int> GetSourceRange() const
	{
		return std::tuple{ m_location.GetOffset(), m_location.GetOffset() };
	}
};
class OpenDependent final
{
public:
	xtd::SourceLocation m_location;
	std::wstring ToString() const
	{
		return L"<";
	}
	std::tuple<int, int> GetSourceRange() const
	{
		return std::tuple{ m_location.GetOffset(), m_location.GetOffset() + 1 };
	}
};
class CloseDependent final
{
public:
	xtd::SourceLocation m_location;
	std::wstring ToString() const
	{
		return L">";
	}
	std::tuple<int, int> GetSourceRange() const
	{
		return std::tuple{ m_location.GetOffset(), m_location.GetOffset() + 1 };
	}
};
class NewLine final
{
public:
	xtd::SourceLocation m_location;
	std::wstring ToString() const
	{
		return L"\r\n";
	}

	std::tuple<int, int> GetSourceRange() const
	{
		return std::tuple{ m_location.GetOffset(), m_location.GetOffset() + 2 };
	}
};
class OpenRangeComment final
{
public:
	xtd::SourceLocation m_location;
	std::wstring ToString() const
	{
		return L"//*";
	}

	std::tuple<int, int> GetSourceRange() const
	{
		return std::tuple{ m_location.GetOffset(), m_location.GetOffset() + 3 };
	}
};
class CloseRangeComment final
{
public:
	xtd::SourceLocation m_location;
	std::wstring ToString() const
	{
		return L"*//";
	}
	std::tuple<int, int> GetSourceRange() const
	{
		return std::tuple{ m_location.GetOffset(), m_location.GetOffset() + 3 };
	}
};
class StartLineComment final
{
public:
	xtd::SourceLocation m_location;
	std::wstring ToString() const
	{
		return L"/*";
	}

	std::tuple<int, int> GetSourceRange() const
	{
		return std::tuple{ m_location.GetOffset(), m_location.GetOffset() + 2 };
	}
};
class Trash final
{
public:
	wchar_t m_trash;
	xtd::SourceLocation m_location;
	std::wstring ToString() const
	{
		return (std::wstring(L"<") + m_trash) + L">";
	}
	std::tuple<int, int> GetSourceRange() const
	{
		return std::tuple{ m_location.GetOffset(), m_location.GetOffset() + 1 };
	}
};
class Numeric final
{
	xtd::SourceLocation m_location;

	std::wstring ToString() const
	{
		return L"number";
	}
	std::tuple<int, int> GetSourceRange() const
	{
		return std::tuple{ m_location.GetOffset(), m_location.GetOffset() + 1 };
	}
};
class String final
{
	xtd::SourceLocation m_location;

	std::wstring ToString() const
	{
		return L"string";
	}

	std::tuple<int, int> GetSourceRange() const
	{
		return std::tuple{ m_location.GetOffset(), m_location.GetOffset() + 1 };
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

	bool ReadFixed(std::wstring_view text)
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

	std::span<const wchar_t> ReadWhileAnyOf(std::wstring_view anyOf)
	{
		return std::span<const wchar_t>(m_span).subspan(0, std::invoke([&]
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

			}));

	}
	std::span<const wchar_t> ReadWhileInRanges(std::tuple<int,int> a, std::tuple<int,int> b, std::tuple<int,int> c, std::tuple<int,int> d)
	{
		return std::span<const wchar_t>(m_span).subspan(0, std::invoke([&]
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

			}));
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

	bool IsPuctuation() const
	{
		return this->Is<xtd::TypeCollection<OpenList,
											OpenBlock,
											CloseBlock,
											OpenTuple,
											CloseTuple,
											EndStatemnet,
											Separator,
											OpenDependent,
											CloseDependent>>();
	}

	bool IsCompileTimeOperator() const
	{
		return Is<Operator, xtd::TypeCollection<OperatorAccess, OperatorEval, OperatorMaybe>>();
	}

	std::tuple<int,int>	GetSourceRange() const
	{
		return Invoke([](const auto& p) {return p.GetSourceRange(); });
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
	static std::wstring ToString(std::span<const Token> source);
	static std::wstring ToJsonHighlights(std::span<const Token> source)
	{
		Out o;

		for (const auto& t : source)
		{
			auto [f1, f2] = t.GetSourceRange();
			o.AddHighlight(Highlight::Empty()
				.WithColor(t.IsPuctuation()		     ? COL_Punctuation :
					       t.IsCompileTimeOperator() ? COL_CompileTimeOperator :
						   t.Is<Name>()              ? COL_RuntimeName :
						   t.Is<Operator>()          ? COL_RuntimeOperator:
													   COL_Punctuation)
				.WithLocation(f1,f2));
		}

		return o.GetHiglightsAsJson();

	}
	static void SubmitHighlights(std::span<const Token> source)
	{
		auto& o = Out::GetStandardOut();

		for (const auto& t : source)
		{
			auto [f1, f2] = t.GetSourceRange();

			o.AddHighlight(Highlight::Empty()
				.WithColor(t.IsPuctuation() ? COL_Punctuation :
					t.IsCompileTimeOperator() ? COL_CompileTimeOperator :
					t.Is<Name>() ? COL_RuntimeName :
					t.Is<Operator>() ? COL_RuntimeOperator :
					COL_Punctuation)
				.WithLocation(f1, f2));
		}
	}	
	static std::vector<Token> OnlySemantic(std::span<const Token> tokens)
	{
		std::vector<Token> tks;
		for (const auto& tk : tokens)
		{
			if (tk.IsSemantic())
			{
				tks.push_back(tk);
			}
		}
		return tks;
	}
};



