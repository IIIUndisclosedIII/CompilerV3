#include "TokenStructures.h"


std::wstring Structures::ParseToString(std::wstring_view text)
{
	static const std::wstring EMPTY;

	auto gnTokens = Tokens::GenerateFromSource(text);

	std::vector<Token> tokens;

	for (const auto& w : gnTokens)
	{
		if (w.IsSemantic())
		{
			tokens.push_back(w);
		}
	}

	std::span<Token> k = tokens;
	ConsumableSpan tk(k);
	const auto value = Tokens::ToString(k);
	return Expression::Read(tk).transform(&Expression::ToString).value_or(EMPTY);
}

std::optional<Expression> Structures::Parse(std::wstring_view text)
{
	static const std::wstring EMPTY;
	auto gnTokens = Tokens::GenerateFromSource(text);

	std::vector<Token> tokens;
	for (const auto& w : gnTokens)
	{
		if (w.IsSemantic())
		{
			tokens.push_back(w);
		}
	}

	std::span<Token> k = tokens;
	ConsumableSpan tk(k);

	const auto value = Tokens::ToString(k);
	return Expression::Read(tk);	
}
