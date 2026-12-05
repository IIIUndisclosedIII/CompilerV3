#include "TokenStructures.h"
#include "classes.h"

class HssExpression;

struct PreParserSpan
{
private:
	std::stack<std::span<const LeafExpression<Expression>>> m_savepoints;
	std::span<const LeafExpression<Expression>> m_span;

public:

	PreParserSpan(std::span<const LeafExpression<Expression>> s)
		: m_span(s) {
	}

	auto CreateSavePoint()
	{
		m_savepoints.push(m_span);
		return onDelete([span = m_span, &savepoints = m_savepoints]
			{
				if (savepoints.top().data() == span.data())
				{
					savepoints.pop();
				}
			});
	};

	void RestoreLastSavePoint()
	{
		m_span = m_savepoints.top();
	}

	void DeleteLastSavePoint()
	{
		m_savepoints.pop();
	}

	bool IsEmpty() const
	{
		return m_span.empty();
	}

	const LeafExpression<Expression>& Peek()
	{
		return m_span.front();
	}

	LeafExpression<Expression> Consume()
	{
		auto& s = m_span[0];
		m_span = m_span.subspan(1);
		return s;
	}


	static PreParserSpan FromSingle(LeafExpression<Expression> l)
	{

	}
};

template<typename T>
inline std::optional<T> Take(PreParserSpan& s)
{
	if (s.IsEmpty())
		return std::nullopt;

	if (const auto t = s.Peek().As<T>())
		return *s.Consume().As<T>();

	return std::nullopt;

};

template<typename T>
inline std::optional<T> Take(PreParserSpan& s, auto&& fn)
{
	if (s.IsEmpty())
		return std::nullopt;

	if (const auto t = s.Peek().As<T>(); t and fn(*t))
		return *s.Consume().As<T>();

	return std::nullopt;

};


template<class Exp>
auto ParseLineWithEmptyNodes(std::vector<ExpressionOrEndStatement<Expression>> input)
{
	for (std::size_t i = 1; i < input.size(); ++i)
	{
		if (input[i - 1].Is<EndStatemnet>() and input[i].Is<EndStatemnet>())
		{
			input.insert(input.begin() + i,ExpressionOrEndStatement<Expression>(Expression({})));

			++i;
		}
	}


	std::vector<Exp> exps;
	for (const auto exp : input)
	{
		if (exp.As<Expression>()->m_elements.size() == 0)
		{
			exps.push_back(Exp({}));
			continue;
		}

		PreParserSpan p(exp.As<Expression>()->m_elements);
		exps.push_back(*Exp::Read(p));
	}

	return exps;
}

template<class Exp>
auto ParseLineWithEmptyNodes(std::vector<ExpressionOrSeparator<Expression>> input)
{
	for (std::size_t i = 1; i < input.size(); ++i)
	{
		if (input[i - 1].Is<Separator>() and input[i].Is<Separator>())
		{
			input.insert(input.begin() + i, ExpressionOrSeparator<Expression>(Expression({})));
			++i;
		}
	}

	std::vector<Exp> exps;
	for (const auto exp : input)
	{
		if (exp.As<Expression>()->m_elements.size() == 0)
		{
			exps.push_back(Exp({}));
			continue;
		}

		PreParserSpan k(exp.As<Expression>()->m_elements);
		exps.push_back(*Exp::Read(k));
	}

	return exps;
}


class HssValue
{
public:
	Value m_value;
public:
	HssValue(Value val) : m_value(val) {}

	static std::optional<HssValue> Read(PreParserSpan& span)
	{
		if (const auto value = Take<Value>(span))
			return HssValue(*value);

		return std::nullopt;
	}

};

template<class Exp>
class HssListExpression final
{
public:	
	std::vector<Exp> m_expression;

public:	
	static std::optional<HssListExpression<Exp>> Read(PreParserSpan& input)
	{
		if (const auto list = Take<ListExpression<Expression>>(input))
		{
			return HssListExpression(ParseLineWithEmptyNodes<Exp>(list->m_elements));
		}

		return std::nullopt;
	}
};



template<class Exp>
class HssBlockExpression final
{
public:
	std::vector<Exp> m_entries;

public:
	static std::optional<HssBlockExpression<Exp>> Read(PreParserSpan& input)
	{
		if (const auto list = Take<BlockExpression<Expression>>(input))
		{
			const auto exps = ParseLineWithEmptyNodes<Exp>(list->m_elements);
			return HssBlockExpression(exps);
		}

		return std::nullopt;
	}
};

template<class Exp>
class HssTupleExpression final
{
public:
	std::vector<Exp> m_entries;

public:
	static std::optional<HssTupleExpression<Exp>> Read(PreParserSpan& input)
	{
		if (const auto list = Take<TupleExpression<Expression>>(input))
			return HssTupleExpression<Exp>(ParseLineWithEmptyNodes<Exp>(list->m_elements));

		return std::nullopt;
	}
};

template<class Exp>
class HssIfExpression final
{
public:
	Exp condition;
	Exp trueCase;

public:
	static std::optional<HssIfExpression<Exp>> Read(PreParserSpan& input)
	{
		if (const auto ife = Take<IfExpression<Expression>>(input))
		{
			PreParserSpan expSpan(ife->m_condition->m_elements);
			PreParserSpan blockSpan(ife->m_block.m_elements);

			auto condition =  Exp::Read(expSpan);
			auto rblock = Exp::Read(blockSpan);

			return HssIfExpression<Exp>{ *condition, *rblock };
		}

		return std::nullopt;
	}
};

template<class Exp>
class HssDependentExpression final
{
public:
	std::vector<Exp> m_entries;

public:
	static std::optional<HssDependentExpression<Exp>> Read(PreParserSpan& input)
	{
		if (const auto list = Take<DependentExpression<Expression>>(input))
			return HssDependentExpression(ParseLineWithEmptyNodes<Exp>(list->m_elements));

		return std::nullopt;
	}
};

template<class Exp>
class HssLambdaExpression final
{
public:
	Exp m_args;
	std::optional<Exp> m_type;
	Exp m_result;

	HssLambdaExpression(Exp arg, std::optional<Exp> type, Exp result) : m_args(arg),m_type(type),m_result(result){}

public:
	static std::optional<HssLambdaExpression> Read(PreParserSpan& input)
	{
		const auto tuple = HssTupleExpression<Exp>::Read(input);
		const auto impl  = Take<Value>(input)->As<Operator>();
		const auto type  = Exp::Read(input);
		const auto block = HssBlockExpression<Exp>::Read(input);

		if (not tuple or not block)
			return std::nullopt;

		return HssLambdaExpression(Exp::FromSingle(*tuple),type, Exp::FromSingle(*block));
	}
};


template<class Exp>
class HssLeafExpression : public std::OneOf<HssValue, HssListExpression<Exp>, HssBlockExpression<Exp>, HssTupleExpression<Exp>, HssIfExpression<Exp>, HssLambdaExpression<Exp>, HssDependentExpression<Exp>>
{
public:
	using std::OneOf<HssValue, HssListExpression<Exp>, HssBlockExpression<Exp>, HssTupleExpression<Exp>, HssIfExpression<Exp>, HssLambdaExpression<Exp>, HssDependentExpression<Exp>>::OneOf;

public:
	static std::optional<HssLeafExpression<Exp>> Read(PreParserSpan& input)
	{	
		const auto savepoint = input.CreateSavePoint();

		if (const auto lambda = HssLambdaExpression<Exp>::Read(input))
			return HssLeafExpression<Exp>(*lambda);

		input.RestoreLastSavePoint();

		if (const auto optList = HssListExpression<Exp>::Read(input))
			return HssLeafExpression<Exp>(*optList);

		input.RestoreLastSavePoint();

		if (const auto optBlock = HssBlockExpression<Exp>::Read(input))
			return HssLeafExpression<Exp>(*optBlock);

		input.RestoreLastSavePoint();

		if (const auto optTuple = HssTupleExpression<Exp>::Read(input))
			return HssLeafExpression<Exp>(*optTuple);

		input.RestoreLastSavePoint();

		if (const auto optIf = HssIfExpression<Exp>::Read(input))
			return HssLeafExpression<Exp>(*optIf);

		input.RestoreLastSavePoint();
						
		if (const auto depen = HssDependentExpression<Exp>::Read(input))
			return HssLeafExpression<Exp>(*depen);

		if (const auto value = HssValue::Read(input))
			return HssLeafExpression<Exp>(*value);

		input.RestoreLastSavePoint();
		return std::nullopt;
	}

};


class HssExpression
{
public:
	std::vector<HssLeafExpression<HssExpression>> m_expressions;

public:

	explicit HssExpression(std::vector<HssLeafExpression<HssExpression>> exp)
		: m_expressions(std::move(exp))
	{
	}

	bool IsEmptyNode() const
	{

	}

	static auto FromSingle(HssLeafExpression<HssExpression> xp)
	{
		return HssExpression({ HssLeafExpression<HssExpression>(xp) });
	}

	static auto Empty()
	{
		return HssExpression({ });
	}

	static std::optional<HssExpression> Read(PreParserSpan& input)
	{
		auto exp = HssExpression::Empty();

		while (not input.IsEmpty())
		{
			if (const auto optL = HssLeafExpression<HssExpression>::Read(input))
			{
				exp.m_expressions.push_back(*optL);
			}
		}
		return exp;

	}
};








