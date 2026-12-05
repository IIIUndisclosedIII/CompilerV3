#pragma once
#include <vector>
#include <memory>
#include "Precedences.h"

class ref_name final : public Literal {public:using Literal::Literal;};

template<typename TT>
class invoke final
{
public:
	invoke(TT invokable, std::vector<TT> args)
		: m_invokeable(std::indirect<TT>::FromPtr(new TT(std::move(invokable))))
		, m_arguments(std::move(args))
	{
	}

	std::wstring ToString() const;


private:
	std::indirect<TT> m_invokeable;
	std::vector<TT> m_arguments;
};

template<typename TT>
class declare final
{
public:
	declare(TT typeexpr, ref_name name)
		: m_type(std::move(typeexpr))
		, m_name(std::move(name))
	{
	}

public:
	std::indirect<TT> m_type;
	ref_name m_name;
};

class ISemantics;

template<typename TT>
using TSemanticV = std::OneOf<ref_name,invoke<TT>,declare<TT>>;

class ISemantics : public TSemanticV<ISemantics>
{
public:
	using TSemanticV<ISemantics>::OneOf;

	std::wstring ToString() const;
};

ISemantics FromHierarchy(const Invocation<IExpression>& incov);
std::vector<ISemantics> FromHierarchy(const Sequence<IExpression>& seq);
std::vector<ISemantics> FromHierarchy(const UnorderedCollection<IExpression>& seq);
ISemantics FromHierarchy(const Declaration<IExpression>& seq);
ISemantics FromHierarchy(const Literal& seq);
ISemantics FromHierarchy(const ExpressionHole& seq);
ISemantics FromHierarchy(const FunctionLiteral<IExpression>& hole);
ISemantics FromHierarchy(const ExpressionClumb<IExpression>& hole);
ISemantics FromHierarchy(const HIfExpression<IExpression>& hole);
ISemantics FromHierarchy(const IExpression& expr);


class Semantics
{
public:
	static ISemantics BuildSemantics(std::wstring_view text);
};

template<typename TT>
inline std::wstring invoke<TT>::ToString() const
{
	return "invoke(" + m_invokeable->ToString() + "," + FoldToString(m_arguments) + ")";
}
