#include "ContextFreeSemantics.h"


ISemantics FromHierarchy(const Invocation<IExpression>& incov)
{
	auto literal =	FromHierarchy(incov.GetLiteral());
	auto sequence = FromHierarchy(incov.GetSequence());

	return ISemantics(invoke<ISemantics>(std::move(literal), std::move(sequence)));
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
	return declare<ISemantics>(FromHierarchy(*seq.m_typeExpression), FromHierarchy(seq.m_name));
}

ISemantics FromHierarchy(const Literal& seq)
{
	return ref_name(seq);
}
ISemantics FromHierarchy(const ExpressionHole& hole)
{
	return ref_name(L"emptynode");
}

ISemantics FromHierarchy(const FunctionLiteral<IExpression>& function)
{
	return MakeFunctionType(function);
}

ISemantics FromHierarchy(const ExpressionClumb<IExpression>& function)
{
	return FromHierarchy(function.m_exprs[0]);
}

ISemantics FromHierarchy(const HIfExpression<IExpression>& hole)
{
	auto a = FromHierarchy(*hole.m_if);
	auto b = FromHierarchy(*hole.m_body);

	invoke<ISemantics> sema(ref_name(ifnode, std::vector<ISemantics>{a, b});
	return ISemantics(sema);
}

ISemantics FromHierarchy(const IExpression& expr)
{
	return expr.Invoke([](const auto&& p) {return FromHierarchy(p); });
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
	if (Is<type0>())
		return L"type0";

	if (const auto* const p = As<hierch<ref_name<ISemantics>>>())
		return L"";// p->m_value.m_name;

	if (const auto* const p = As<hierch<invoke<ISemantics>>>())
		return p->m_value.ToString();

	if (const auto* const p = As<hierch<error_node<ISemantics>>>())
		return L"error_node("+ FoldToString(p->m_value.m_arguments) + L")";

	if (const auto* const p = As<hierch<declare<ISemantics>>>())
		return p->m_value.m_name.m_name;

	throw std::exception();
}













