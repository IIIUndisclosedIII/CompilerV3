#pragma once
#include <vector>
#include <memory>
#include "Precedences.h"

namespace nsContextFree
{

class ref final : public Literal
{
public:
	using Literal::Literal;
	ref(const Literal& l) : Literal(l) {};

	static ref FromString(std::wstring_view m)
	{
		return Precedences::FromPreParser(HssValue(Value(Name(std::wstring(m)))));
	}

};

template<typename TT>
class invoke final
{
private:
	invoke(TT invokable, std::vector<TT> args)
		: m_invokeable(std::indirect<TT>::FromPtr(new TT(std::move(invokable))))
		, m_arguments(std::move(args))
	{
	}

	std::wstring ToString() const;


	std::indirect<TT> m_invokeable;
	std::vector<TT> m_arguments;

public:

	static invoke<TT> FromParts(TT invokable, std::vector<TT> args)
	{
		return invoke(std::move(invokable), std::move(args));
	}
};

template<typename TT>
class controlFlow final
{
private:
	controlFlow(std::indirect<TT> condition, std::indirect<TT> trueCase)
		: m_condition(std::move(condition))
		, m_trueCase(std::move(trueCase))
	{
	}

	std::wstring ToString() const;


	std::indirect<TT> m_condition;
	std::indirect<TT> m_trueCase;

public:

	static controlFlow<TT> FromParts(std::indirect<TT> condition, std::indirect<TT> trueCase)
	{
		return controlFlow<TT>(std::move(condition), std::move(trueCase));
	}
};



template<typename TT>
class declare final
{
public:
	declare(std::indirect<TT> typeexpr, ref name)
		: m_type(std::move(typeexpr))
		, m_name(std::move(name))
	{
	}

public:
	std::indirect<TT> m_type;
	ref m_name;
};


template<typename TT>
class lambda final
{
private:
	std::vector<TT> m_args;
	std::vector<TT> m_body;

	lambda(std::vector<TT> args, std::vector<TT> body)
		: m_args(args),
		m_body(body)
	{

	}
public:
	static lambda<TT> FromParts(std::vector<TT> args, std::vector<TT> body)
	{
		return lambda<TT>(args, body);
	}

};

class ISemantics;

template<typename TT> using TSemanticV = std::OneOf<controlFlow<TT>, ref,invoke<TT>,declare<TT>, lambda<TT>>;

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
	return L"invoke(" + m_invokeable->ToString() + L"," + FoldToString(m_arguments) + L")";
}

}
