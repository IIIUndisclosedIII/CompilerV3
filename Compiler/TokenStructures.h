#pragma once
#include <span>
#include <optional>
#include "Tokens.h"
#include <variant>
#include <vector>
#include <ranges>
#include <generator>
#include <stack>
#include "classes.h"
#include "tools.h"
#include "Errors.h"

using ConsumableSpan = xtd::ConsumableSpan<Token>;


template<typename T>
inline std::optional<T> Take(ConsumableSpan& s)
{
	if (s.IsEmpty())
		return std::nullopt;

	if (const auto t = s.Peek().As<T>())
		return *s.Consume().As<T>();

	return std::nullopt;

};

template<typename T>
inline std::optional<T> Take(ConsumableSpan& s, auto&& fn)
{
	if (s.IsEmpty())
		return std::nullopt;

	if (const auto t = s.Peek().As<T>(); t and fn(*t))
		return *s.Consume().As<T>();

	return std::nullopt;

};


template<typename TExpression>
struct ExpressionOrSeparator : xtd::OneOf<TExpression, Separator>
{
	using xtd::OneOf<TExpression, Separator>::OneOf;

	bool IsSeparator() const
	{
		return this->Is<Separator>();
	}

	bool IsExpression() const
	{
		return this->Is<TExpression>();
	}

	bool IsEmpty() const
	{
		if (IsSeparator())
			return false;

		return this->As<TExpression>()->IsEmptyExpression();
	}

	static std::optional<ExpressionOrSeparator> Read(ConsumableSpan& span)
	{
		if (span.IsEmpty())
			return std::nullopt;


		if (const auto optValue = Take<Separator>(span))
			return ExpressionOrSeparator(*optValue);

		if (const auto optExpr = TExpression::Read(span))
			return ExpressionOrSeparator(*optExpr);

		return std::nullopt;
	}

	std::wstring ToString() const
	{
		if (this->Is<Separator>())
			return L",";

		return this->As<TExpression>()->ToString();
	}

};

template<typename TExpression>
struct ExpressionOrEndStatement : xtd::OneOf<TExpression, EndStatemnet>
{
	using xtd::OneOf<TExpression, EndStatemnet>::OneOf;

	bool IsEndStatement() const
	{
		return this->Is<EndStatemnet>();
	}

	bool IsExpression() const
	{
		return this->Is<TExpression>();
	}

	bool IsEmpty() const
	{
		if (IsEndStatement())
			return false;

		return this->As<TExpression>()->IsEmptyExpression();
	}

	static std::optional<ExpressionOrEndStatement> Read(ConsumableSpan& span)
	{
		if (span.IsEmpty())
			return std::nullopt;

		if (const auto endStatement = span.Peek().As<EndStatemnet>())
		{
			span.Consume();
			return ExpressionOrEndStatement(*endStatement);
		}

		if (const auto optExpr = TExpression::Read(span))
			return optExpr;

		return std::nullopt;
	}

	std::wstring ToString() const
	{
		if (this->Is<EndStatemnet>())
			return L",";

		return this->As<TExpression>()->ToString();
	}

};


template<class Expression>
struct ListExpression
{
	std::vector<ExpressionOrSeparator<Expression>> m_elements;

public:

	static std::optional<ListExpression> Read(ConsumableSpan& tokens)
	{
		const auto savePoint = tokens.CreateSavePoint();

		auto optOpen = Take<OpenList>(tokens);

		if (not optOpen)
			return std::nullopt;

		std::vector<ExpressionOrSeparator<Expression>> elements;

		while (auto opt = ExpressionOrSeparator<Expression>::Read(tokens))
		{
			if (opt->IsEmpty())
				break;

			elements.push_back(*opt);
		}

		auto optClose = Take<CloseList>(tokens);

		if (not optClose)
		{
			Out::GetStandardOut().Print(Info::Empty().WithMsg(msgs::MissingClosingTag::WithToken(L']')));
			return std::nullopt;
		}

		return ListExpression::FromMany(elements);
	}

	ListExpression(std::vector<ExpressionOrSeparator<Expression>> value)
		: m_elements(std::move(value))
	{

	}
	static ListExpression FromMany(std::vector<ExpressionOrSeparator<Expression>> value)
	{
		return ListExpression(std::move(value));
	}

	std::wstring ToString() const
	{
		std::wstring s = L"ListExpression{";

		for (const auto& value : m_elements)
		{
			s += value.ToString();
		}

		s += L"}";
		return s;

	}

};

template<class Expression>
struct DependentExpression
{
	std::vector<ExpressionOrSeparator<Expression>> m_elements;

public:
	
	static std::optional<DependentExpression> Read(ConsumableSpan& tokens)
	{
		const auto saved = tokens.CreateSavePoint();

		auto optOpen =  Take<OpenDependent>(tokens);
		
		if (not optOpen)
			return std::nullopt;

		std::vector<ExpressionOrSeparator<Expression>> elements;

		while (auto opt = ExpressionOrSeparator<Expression>::Read(tokens))
		{
			if (opt->IsEmpty())
				break;

			elements.push_back(*opt);
		}

		auto optClose = Take<CloseDependent>(tokens);

		if (not optClose)
		{
			Out::GetStandardOut().Print(Info::Empty().WithMsg(msgs::MissingClosingTag::WithToken(L'>')));
			return std::nullopt;
		}

		return DependentExpression::FromMany(elements);
	}

	DependentExpression(std::vector<ExpressionOrSeparator<Expression>> value)
		: m_elements(std::move(value))
	{

	}
	static DependentExpression FromMany(std::vector<ExpressionOrSeparator<Expression>> value)
	{
		return DependentExpression(std::move(value));
	}

	std::wstring ToString() const
	{
		std::wstring s = L"DependentExpression{";

		for (const auto& value : m_elements)
		{
			s += value.ToString();
		}

		s += L"}";
		return s;
		
	}

};

template<class Expression>
struct TupleExpression
{
	std::vector<ExpressionOrSeparator<Expression>> m_elements;

public:

	static std::optional<TupleExpression> Read(ConsumableSpan& tokens)
	{
		const auto saved = tokens.CreateSavePoint();

		auto optOpen = Take<OpenTuple>(tokens);

		if (not optOpen)
			return std::nullopt;

		std::vector<ExpressionOrSeparator<Expression>> elements;

		while (auto opt = ExpressionOrSeparator<Expression>::Read(tokens))
		{
			if (opt->IsEmpty())
				break;

			elements.push_back(*opt);
		}

		auto optClose = Take<CloseTuple>(tokens);

		if (not optClose)
		{
			Out::GetStandardOut().Print(Info::Empty().WithMsg(msgs::MissingClosingTag::WithToken(L')')));
			return std::nullopt;
		}

		return TupleExpression::FromMany(elements);
	}

	TupleExpression(std::vector<ExpressionOrSeparator<Expression>> value)
		: m_elements(std::move(value))
	{

	}
	static TupleExpression FromMany(std::vector<ExpressionOrSeparator<Expression>> value)
	{
		return TupleExpression(std::move(value));
	}
	std::wstring ToString() const
	{
		std::wstring s = L"TupleExpression{";

		for (const auto& value : m_elements)
		{
			s += value.ToString();
		}

		s += L"}";
		return s;

	}

};

template<class Expression>
struct BlockExpression
{
	std::vector<ExpressionOrEndStatement<Expression>> m_elements;

public:

	static std::optional<BlockExpression> Read(ConsumableSpan& tokens)
	{
		const auto saved = tokens.CreateSavePoint();

		auto optOpen = Take<OpenBlock>(tokens);

		if (not optOpen)
			return std::nullopt;

		std::vector<ExpressionOrEndStatement<Expression>> elements;

		while (auto opt = ExpressionOrEndStatement<Expression>::Read(tokens))
		{
			if (opt->IsEmpty())
				break;

			elements.push_back(*opt);
		}

		auto optClose = Take<CloseBlock>(tokens);

		if (not optClose)
		{
			Out::GetStandardOut().Print(Info::Empty().WithMsg(msgs::MissingClosingTag::WithToken(L'}')));
			return std::nullopt;
		}

		return BlockExpression::FromMany(elements);
	}

	BlockExpression(std::vector<ExpressionOrEndStatement<Expression>> value)
		: m_elements(std::move(value))
	{

	}
	static BlockExpression FromMany(std::vector<ExpressionOrEndStatement<Expression>> value)
	{
		return BlockExpression(std::move(value));
	}

	std::wstring ToString() const
	{
		std::wstring s = L"BlockExpression{";

		for (const auto& value : m_elements)
		{
			s += value.ToString();
		}

		s += L"}";
		return s;

	}

};
class Value : public xtd::OneOf<Name, Operator, Numeric, Substructural>
{
public:
	using xtd::OneOf<Name, Operator, Numeric, Substructural>::OneOf;

	static std::optional<Value> Read(ConsumableSpan& span)
	{
		if (const auto optValue = Take<Name>(span))
			return Value{ *optValue };

		if (const auto optOperator = Take<Operator>(span))
			return Value{ *optOperator };

		if (const auto optNumeric = Take<Numeric>(span))
			return Value{ *optNumeric };

		if (const auto optNumeric = Take<Substructural>(span))
			return Value{ *optNumeric };

		return std::nullopt;
	}

	std::wstring ToString() const
	{
		return std::wstring(L"Value<") + Invoke([](const auto& v){return Token(v).ToString();}) + L">";
	}

	xtd::SourceRange GetSourceRange() const
	{
		return Invoke([](const auto& w){return w.GetSourceRange();});
	}
};


template<class Expression>
struct IfExpression
{
	xtd::indirect<Expression> m_condition;
	Expression m_block;

public:

	static std::optional<IfExpression<Expression>> Read(ConsumableSpan& tokens)
	{
		const auto saved = tokens.CreateSavePoint();

		auto optIf = Take<If>(tokens);

		if (not optIf)
			return std::nullopt;

		const auto optOpen = Take<OpenTuple>(tokens);

		if (not optOpen)
			return std::nullopt;

		const auto optExp = Expression::Read(tokens);

		if (not optExp)
			return std::nullopt;
		
		const auto optClose = Take<CloseTuple>(tokens);


		if (not optClose)
			return std::nullopt;

		const auto optBlock = Expression::Read(tokens);

		if (not optBlock)
			return std::nullopt;


		return IfExpression<Expression>::FromParts(*optExp, *optBlock);
	}

	IfExpression(xtd::indirect<Expression> t, Expression b)
		: m_condition(std::move(t))
		, m_block(std::move(b))
	{

	}

	static IfExpression<Expression> FromParts(Expression t, Expression b)
	{
		return IfExpression<Expression>(xtd::indirect<Expression>::FromValue(std::move(t)), std::move(b));
	}

	std::wstring ToString() const
	{
		return L"If" + m_condition->ToString() + m_block.ToString();
	}

};
struct RegionStatement
{
	Name m_name;

public:

	static std::optional<RegionStatement> Read(ConsumableSpan& tokens)
	{
		const auto saved = tokens.CreateSavePoint();

		auto optRegion = Take<Region>(tokens);

		if (not optRegion)
			return std::nullopt;

		const auto optName = Take<Name>(tokens);

		if (not optName)
			return std::nullopt;

		return RegionStatement::FromParts(*optName);
	}

	RegionStatement(Name name)
		: m_name(name)
	{
	}

	static RegionStatement FromParts(Name n)
	{
		return RegionStatement(n);
	}

	std::wstring ToString() const
	{
		return L"region " + m_name.ToString();
	}

};

template<class Expression> struct LeafExpression
	: public xtd::OneOf<Value,
					ListExpression<Expression>,
					BlockExpression<Expression>,
					TupleExpression<Expression>,
					IfExpression<Expression>,
					DependentExpression<Expression>>
{
public:

	using xtd::OneOf<Value,
		ListExpression<Expression>,
		BlockExpression<Expression>,
		TupleExpression<Expression>,
		IfExpression<Expression>,
		DependentExpression<Expression>>::OneOf;

	static std::optional<LeafExpression<Expression>> Read(ConsumableSpan& span)
	{
		const auto saved = span.CreateSavePoint();
		
		if (const auto optValue = Value::Read(span))
			return *optValue;

		span.RestoreLastSavePoint();

		if (const auto optList = ListExpression<Expression>::Read(span))
			return *optList;

		span.RestoreLastSavePoint();

		if (const auto optBlock = BlockExpression<Expression>::Read(span))
			return *optBlock;

		span.RestoreLastSavePoint();

		if (const auto optTuple = TupleExpression<Expression>::Read(span))
			return *optTuple;

		span.RestoreLastSavePoint();

		if (const auto optDep = DependentExpression<Expression>::Read(span))
			return *optDep;
		
		span.RestoreLastSavePoint();

		if (const auto optIf = IfExpression<Expression>::Read(span))
			return *optIf;

		span.RestoreLastSavePoint();

		return std::nullopt;
	}
	std::wstring ToString() const
	{
		return this->Invoke([](const auto& k) {return k.ToString(); });
	}

};

struct Expression
{
	std::vector<LeafExpression<Expression>> m_elements;

	Expression(std::vector<LeafExpression<Expression>> value)
		: m_elements(std::move(value))
	{

	}

public:

	bool IsEmptyExpression() const
	{
		return m_elements.empty();
	}

	static std::optional<Expression> Read(ConsumableSpan& span)
	{
		std::vector<LeafExpression<Expression>> res;

		while (const auto optSubExpr = LeafExpression<Expression>::Read(span))
		{
			res.push_back(*optSubExpr);
		}

		return Expression(std::move(res));
	}

	std::wstring ToString() const
	{
		std::wstring a;
		for (const auto& tan : m_elements)
		{
			a += tan.ToString();
		}

		return a;

	}

};


class File
{
	std::optional<RegionStatement> m_regionDeclaration;
	Expression m_content;

public:
	File(std::optional<RegionStatement> region, Expression expr)
		: m_regionDeclaration(std::move(region))
		, m_content(std::move(expr))
	{

	}


	template<class TT>
	auto& GetRegionStatement(this TT& self)
	{
		return self.m_regionDeclaration;
	}

	template<class TT>
	auto& GetExpression(this TT& self)
	{
		return self.m_content;
	}



	static std::optional<File> Read(ConsumableSpan& span)
	{
		span.RestoreLastSavePoint();

		const auto regionStatement = RegionStatement::Read(span);
		
		const auto expr = Expression::Read(span);

		if (not expr)
			return std::nullopt;

		return File(std::move(regionStatement), std::move(*expr));
	}

};

class Structures
{
	
public:

static std::wstring ParseToString(std::wstring_view text);
static std::optional<Expression> Parse(std::wstring_view text);

};