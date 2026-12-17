#pragma once
#include "Tokens.h"
#include <span>
#include <generator>
#include <string>
#include <variant>
#include <vector>
#include <functional>
#include <array>
#include <ranges>
#include "Errors.h"
#include "tools.h"

namespace
{

bool IsEqual(std::span<const wchar_t> sp, std::wstring_view w)
{
	return std::wstring_view(sp.data(), sp.size()) == w;
}
 
}

std::generator<Token> Tokens::Tokenize(CCharacterSpan text)
{
	auto location = xtd::SourceLocation::Zero();

	while (not text.GetSavePoint().empty())
	{
		auto once = false;
				
		if (text.ReadFixed(L'['))
		{
			once = true;
			co_yield OpenList{location};
			location = location.WithChars(1);
		}
		if (text.ReadFixed(L']'))
		{
			once = true;
			co_yield CloseList{location};
			location = location.WithChars(1);
		}
		if (text.ReadFixed(L'('))
		{
			once = true;
			co_yield OpenTuple{location};
			location = location.WithChars(1);
		}
		if (text.ReadFixed(L')'))
		{
			once = true;
			co_yield CloseTuple{location};
			location = location.WithChars(1);
		}
		if (text.ReadFixed(L'{'))
		{
			once = true;
			co_yield OpenBlock{location};
			location = location.WithChars(1);
		}
		if (text.ReadFixed('}'))
		{
			once = true;
			co_yield CloseBlock{location};
			location = location.WithChars(1);
		}
		if (text.ReadFixed(L'<'))
		{
			once = true;
			co_yield OpenDependent{location};
			location = location.WithChars(1);
		}
		if (text.ReadFixed(L'>'))
		{
			once = true;
			co_yield CloseDependent{location};
			location = location.WithChars(1);
		}
		if (text.ReadFixed(L','))
		{
			once = true;
			co_yield Separator{location};
			location = location.WithChars(1);
		}
		if (text.ReadFixed(L';'))
		{
			once = true;
			co_yield EndStatemnet{location};
			location = location.WithChars(1);
		}
		if (text.ReadFixed(L"\r\n"))
		{
			once = true;
			co_yield NewLine{location};
			location = location.WithWindowsNewLine();
		}
		if (text.ReadFixed(L"\n"))
		{
			once = true;
			co_yield NewLine{location};
			location = location.WithLinuxNewLine();
		}
		if (text.ReadFixed(L"//-"))
		{
			once = true;
			co_yield StartLineComment{ location };
			location = location.WithChars(3);
		}
		if (text.ReadFixed(L"//*"))
		{
			once = true;
			co_yield OpenRangeComment{location};
			location = location.WithChars(3);
		}
		if (text.ReadFixed(L"*//"))
		{
			once = true;
			co_yield CloseRangeComment{location};
			location = location.WithChars(3);
		}
		if (text.ReadFixed(L'.'))
		{
			once = true;
			co_yield Operator(OperatorDot { location });
			location = location.WithChars(1);
		}
		if (text.ReadFixed(L'+'))
		{
			once = true;
			co_yield Operator(OperatorPlus { location });
			location = location.WithChars(1);
		}
		if (text.ReadFixed(L'-'))
		{
			once = true;
			co_yield Operator(OperatorMinus { location });
			location = location.WithChars(1);
		}
		if (text.ReadFixed(L'*'))
		{
			once = true;
			co_yield Operator(OperatorMult { location });
			location = location.WithChars(1);
		}
		if (text.ReadFixed(L'/'))
		{
			once = true;
			co_yield Operator(OperatorDiv { location });
			location = location.WithChars(1);
		}

		if (text.ReadFixed(L"=>"))
		{
			once = true;
			co_yield Operator(OperatorImpl { location });
			location = location.WithChars(2);
		}
		if (text.ReadFixed(L'='))
		{
			once = true;
			co_yield Operator(OperatorAssign { location });
			location = location.WithChars(1);
		}
		if (text.ReadFixed(L"::"))
		{
			once = true;
			co_yield Operator(OperatorAccess { location });
			location = location.WithChars(2);
		}
		if (const auto digits = text.ReadWhileAnyOf(L"0123456789"); not digits.empty())
		{
			co_yield Numeric{ std::wstring(digits.data(), digits.size()),location};
			location = location.WithChars(digits.size());
			continue;
		}
		if (const auto name = text.ReadWhileInRanges({'a','z'}, {'0', '9'}, {'A', 'Z'}, {'_', '_'}); not name.empty())
		{
			once = true;

			if (IsEqual(name,L"if"))
			{
				co_yield If{location};
				location = location.WithChars(2);
			}
			else if (IsEqual(name,L"or"))
			{
				co_yield Operator(OperatorOr{ location });
				location = location.WithChars(2);
			}
			else if (IsEqual(name,L"and"))
			{
				co_yield Operator(OperatorAnd{ location });
				location = location.WithChars(3);
			}
			else if (IsEqual(name,L"trash"))
			{
				co_yield Operator(OperatorTrash{ location });
				location = location.WithChars(5);
			}
			else if (IsEqual(name, L"maybe"))
			{
				co_yield Operator(OperatorMaybe { location });
				location = location.WithChars(5);
			}
			else if (IsEqual(name, L"eval"))
			{
				co_yield Operator(OperatorEval { location });
				location = location.WithChars(4);
			}
			else if (IsEqual(name, L"as"))
			{
				co_yield Operator(OperatorAs{ location });
				location = location.WithChars(2);
			}
			else if (IsEqual(name, L"____intrinsic"))
			{
				co_yield Substructural(InstrinsicSubstructural{ location });
				location = location.WithChars(std::wstring_view(L"____intrinsic").size());
			}
			else if (IsEqual(name, L"region"))
			{
				co_yield Region(location);
				location = location.WithChars(std::wstring_view(L"region").size());
			}

			else if (IsEqual(name, L"typePerk"))
			{
				co_yield Substructural(TypePerkSubstructural{ location });
				location = location.WithChars(std::wstring_view(L"typePerk").size());
			}
			else
			{
				co_yield Name{std::wstring(name.data(), name.size()), location};
				location = location.WithChars(name.size());
			}

		}
		if (text.ReadFixed(L' ') or text.ReadFixed(L'\t'))
		{
			location = location.WithChars(1);
			continue;
		}
		if (not once and not text.GetSavePoint().empty())
		{
			Out::GetStandardOut().Print(Info::Empty()
										.WithMsg(msgs::SkippedToken::WithToken(text.GetSavePoint().front()))
										.WithSeverity(Severity::unspecified));

			co_yield Trash{text.DropOne(),location};
			location = location.WithChars(1);
		}

	}
	co_yield Eof{};
}

std::vector<Token> Tokens::TokenizeImmediate(std::wstring_view string)
{
	auto gnGen = Tokens::GenerateFromSource(string);
	
	std::vector<Token> token;

	for (const auto& tan : gnGen)
	{
		token.push_back(tan);
	}

	return token;
}

std::generator<Token> Tokens::Simplify(std::generator<Token> tokens, Out& out)
{
	using TIterator = decltype(std::declval<std::generator<Token>>().begin());
	using TTokenState = std::function<std::generator<Token>(TIterator begin)>;

	TTokenState base;
	TTokenState foundLineCommentStart = [&](TIterator begin) -> std::generator<Token>
		{
			for(; begin != std::default_sentinel; ++begin)
			{
				out.AddHighlight(Highlight::Empty().WithLocation(begin.operator*().GetSourceRange()).WithColor(COL_Comment));

				if (not begin.operator*().Is<NewLine>())
					continue;

				co_yield std::ranges::elements_of{ base(std::move(++begin)) };
				co_return;
			}
		};
	TTokenState foundRangeCommentStart = [&](TIterator begin) -> std::generator<Token>
		{
			for (; begin != std::default_sentinel; ++begin)
			{
				out.AddHighlight(Highlight::Empty().WithLocation(begin.operator*().GetSourceRange()).WithColor(COL_Comment));

				if (not begin.operator*().Is<CloseRangeComment>())
					continue;

				co_yield std::ranges::elements_of{ base(std::move(++begin)) };
				co_return;
			}

		};

	base = [&](TIterator begin) -> std::generator<Token>
	{
			for (; begin != std::default_sentinel; ++begin)
			{
				if (begin.operator*().Is<StartLineComment>())
				{
					out.AddHighlight(Highlight::Empty().WithLocation(begin.operator*().GetSourceRange()).WithColor(COL_Comment));
					co_yield std::ranges::elements_of{ foundLineCommentStart(std::move(++begin)) };
					co_return;
				}
				else if (begin.operator*().Is<OpenRangeComment>())
				{
					out.AddHighlight(Highlight::Empty().WithLocation(begin.operator*().GetSourceRange()).WithColor(COL_Comment));
					co_yield std::ranges::elements_of{ foundRangeCommentStart(std::move(++begin)) };
					co_return;
				}
				co_yield *begin;
			}
		};

	co_yield std::ranges::elements_of{ base(std::move(tokens.begin())) };
}
std::generator<Token> Tokens::GenerateFromSource(std::wstring_view text)
{
	return Simplify(Tokenize(CCharacterSpan(std::span(text.data(),text.size()))),Out::GetStandardOut());
}

std::wstring Tokens::ToString(std::wstring_view source)
{	
	std::wstring string;
	for (const auto token : GenerateFromSource(source))
	{
		string.append_range(token.ToString());
		string.append(L" ");
	}
	return string;
}
std::wstring Tokens::ToString(std::span<const Token> source)
{
	std::wstring string;
	for (const auto& w : source)
	{
		string += w.ToString();
	}
	return string;
}

