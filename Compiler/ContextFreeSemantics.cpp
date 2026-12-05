#include "ContextFreeSemantics.h"

namespace nsContextFree
{

	ISemantics FromHierarchy(const Invocation<IExpression>& incov)
	{
		auto literal = FromHierarchy(incov.GetLiteral());
		auto sequence = FromHierarchy(incov.GetSequence());

		return ISemantics(invoke<ISemantics>::FromParts(std::move(literal), std::move(sequence)));
	}

	std::vector<ISemantics> FromHierarchy(const Sequence<IExpression>& seq)
	{
		std::vector<ISemantics> womp;

		for (const auto& s : seq.GetSequence())
		{
			womp.push_back(FromHierarchy(s));
		}
		return womp;
	}

	std::vector<ISemantics> FromHierarchy(const UnorderedCollection<IExpression>& seq)
	{
		std::vector<ISemantics> womp;

		for (const auto& s : seq.GetCollection())
		{
			womp.push_back(FromHierarchy(s));
		}
		return womp;
	}

	ISemantics FromHierarchy(const Declaration<IExpression>& seq)
	{
		declare<ISemantics> d(std::indirect<ISemantics>::FromValue(FromHierarchy(*seq.m_typeExpression)),*FromHierarchy(seq.m_name).As<ref>());
	
		return ISemantics(d);
	}

	ISemantics FromHierarchy(const Literal& seq)
	{
		return ISemantics(ref(seq));
	}

	ISemantics FromHierarchy(const ExpressionHole& hole)
	{
		return ISemantics(ref(L"emptynode"));
	}

	ISemantics FromHierarchy(const FunctionLiteral<IExpression>& function)
	{
		const auto args = FromHierarchy(function.GetArgs());
		const auto body = FromHierarchy(function.GetBody());

		return lambda<ISemantics>::FromParts(args, body);
	}

	ISemantics FromHierarchy(const ExpressionClumb<IExpression>& function)
	{
		return FromHierarchy(function.m_exprs[0]);
	}

	ISemantics FromHierarchy(const HIfExpression<IExpression>& hole)
	{
		auto a = FromHierarchy(*hole.m_if);
		auto b = FromHierarchy(*hole.m_body);

		return ISemantics(controlFlow<ISemantics>::FromParts(std::indirect<ISemantics>::FromValue(a),
															 std::indirect<ISemantics>::FromValue(b)));
	}

	ISemantics FromHierarchy(const IExpression& expr)
	{
		return expr.Invoke([](const auto& p) -> ISemantics
			{
				if constexpr (std::same_as<ISemantics, decltype(FromHierarchy(p))>)
					return FromHierarchy(p);
				else throw std::logic_error("");

			});
	}

	ISemantics Semantics::BuildSemantics(std::wstring_view text)
	{
		const auto hierarch = Precedences::BuildHierarchy(text);
		return FromHierarchy(hierarch);
	}
	std::wstring FoldToString(std::span<const ISemantics> s)
	{
		std::wstring w;

		for (const auto& k : s)
		{
			w += k.ToString() + L",";
		}

		return w;
	}

	std::wstring ISemantics::ToString() const
	{
		if (const auto* const p = As<ref>())
			return L"";

		throw std::exception();
	}
}