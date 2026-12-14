#pragma once
#include <vector>
#include <memory>
#include "Precedences.h"

namespace nsContextFree
{
template<class T>
std::wstring FoldToString(const std::vector<T>& s)
{
	std::wstring w;

	for (const auto& k : s)
	{
		w += k.ToString() + L",";
	}

	return w;
}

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
		: m_invokeable(xtd::indirect<TT>::FromPtr(new TT(std::move(invokable))))
		, m_arguments(std::move(args))
	{
	}



	xtd::indirect<TT> m_invokeable;
	std::vector<TT> m_arguments;

public:

	const TT& GetInvokable() const
	{
		return *m_invokeable;
	}

	const std::vector<TT>& GetArguments() const
	{
		return m_arguments;
	}
	std::wstring ToString() const;
	static invoke<TT> FromParts(TT invokable, std::vector<TT> args)
	{
		return invoke(std::move(invokable), std::move(args));
	}
};

template<typename TT>
class controlFlow final
{
private:
	controlFlow(xtd::indirect<TT> condition, xtd::indirect<TT> trueCase)
		: m_condition(std::move(condition))
		, m_trueCase(std::move(trueCase))
	{
	}

	xtd::indirect<TT> m_condition;
	xtd::indirect<TT> m_trueCase;


public:

	const TT& GetCondition() const
	{
		return *m_condition;
	}
	const TT& GetTrueCase() const
	{
		return *m_condition;
	}

	std::wstring ToString() const;
	static controlFlow<TT> FromParts(xtd::indirect<TT> condition, xtd::indirect<TT> trueCase)
	{
		return controlFlow<TT>(std::move(condition), std::move(trueCase));
	}
};

template<typename TT>
class declare final
{
public:
	declare(xtd::indirect<TT> typeexpr, ref name)
		: m_type(std::move(typeexpr))
		, m_name(std::move(name))
	{
	}

public:
	std::wstring ToString() const
	{
		return L"declare<" + m_type->ToString() + L"," + m_name.ToString() + L">";
	}
	xtd::indirect<TT> m_type;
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

	const std::vector<TT>& GetArgs() const
	{
		return m_args;
	}

	const std::vector<TT>& GetBody() const
	{
		return m_body;
	}

	std::wstring ToString() const
	{
		return L"lambda<" + FoldToString(m_args)+ L"," + FoldToString(m_body) + L">";
	}

	static lambda<TT> FromParts(std::vector<TT> args, std::vector<TT> body)
	{
		return lambda<TT>(args, body);
	}

};

class numeric final
{
public:
	NumericLiteral m_literal;

	std::wstring ToString() const
	{
		return L"numeric(" + m_literal.m_digits + L")";
	}
};

class ISemantics;
template<typename TT> using TSemanticV = xtd::OneOf<controlFlow<TT>, ref,invoke<TT>,declare<TT>, lambda<TT>, numeric>;

class ISemantics : public TSemanticV<ISemantics>
{
public:
	using TControlFlow = controlFlow<ISemantics>;
	using TRef = ref;
	using TInvoke = invoke<ISemantics>;
	using TDeclar = declare<ISemantics>;
	using TLambda = lambda<ISemantics>;
	using TNumeric = numeric;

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

template<typename TT>
inline std::wstring controlFlow<TT>::ToString() const
{
	return L"conditional<" + m_condition->ToString() + L"," + m_trueCase->ToString() + L">";
}

}
