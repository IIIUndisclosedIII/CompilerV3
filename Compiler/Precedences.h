#pragma once

#include <vector>
#include <memory>
#include <ranges>
#include <functional>
#include <array>
#include <ranges>
#include <functional>
#include "classes.h"
#include "HigherSyntacticStructures.h"


class Identifier final : public std::wstring
{
public:
    using std::wstring::wstring;
};

class InfixPlusOperator final {};
class InfixMinusOperator final {};
class InfixMultOperator final {};
class InfixDivOperator final {};
class InfixAssignOperator final{};
class InfixDotOperator final{};
class InfixAsOperator final {};
class ValueOperator : public std::OneOf<InfixPlusOperator,InfixMinusOperator,InfixMultOperator,InfixDivOperator, InfixAssignOperator, InfixDotOperator,InfixAsOperator>
{
    public:
        using std::OneOf<InfixPlusOperator, InfixMinusOperator, InfixMultOperator, InfixDivOperator, InfixAssignOperator, InfixDotOperator,InfixAsOperator>::OneOf;
};

class ConstPrefixOperator final { };
class MaybePrefixOperator final { };
class OrTypeInfixOperator final
{ };
class AndTypeInfixOperator final
{ };
class AccessTypeInfixOperator final
{ };
class TypeOperator final : public std::OneOf<ConstPrefixOperator, MaybePrefixOperator, OrTypeInfixOperator, AndTypeInfixOperator, AccessTypeInfixOperator>
{
public:
    using std::OneOf<ConstPrefixOperator, MaybePrefixOperator, OrTypeInfixOperator, AndTypeInfixOperator, AccessTypeInfixOperator>::OneOf;
};

class HOperator : public std::OneOf<ValueOperator,TypeOperator>
{
public:
    using std::OneOf<ValueOperator, TypeOperator>::OneOf;
};

class Literal : public std::OneOf<Identifier, HOperator>
{
public:
    using std::OneOf<Identifier, HOperator>::OneOf;
    std::wstring ToString() const;
};

class FeedForwardCoroLiteral 
{

};

template<typename TExpression>
class Sequence
{
    Sequence(std::vector<TExpression> seq) : m_sequence(std::move(seq)) {}
public:


    const std::vector<TExpression>& GetSequence() const;
    static Sequence From(TExpression one, TExpression two)
    {
        std::vector<TExpression> vector;
        vector.push_back(std::move(one));
        vector.push_back(std::move(two));
        return Sequence::FromMany(std::move(vector));
    }
    static Sequence FromSingle(TExpression one)
    {
        std::vector<TExpression> vector;
        vector.push_back(std::move(one));
        return Sequence(std::move(vector));
    }
    static Sequence FromMany(std::vector<TExpression> w)
    {
        return Sequence(std::move(w));
    }

    std::wstring ToString() const 
    {
        std::wstring r = L"InOrder<";
        for (const auto& item : m_sequence)
        {
            r += item.ToString() + L",";
        }
        r += L">";
        return r;
    }

private:
    std::vector<TExpression> m_sequence;
};
template<class TExpression>
class FunctionLiteral
{
public:
    FunctionLiteral(Sequence<TExpression> args,  Sequence<TExpression> body)
        : m_args(std::move(args)),
          m_body(std::move(body))
    {}

    std::wstring ToString() const;

    const Sequence<TExpression> GetArgs() const
    {
        return m_args;
    }

    const Sequence<TExpression> GetBody() const
    {
        return m_body;
    }


private:
    Sequence<TExpression> m_args;
    Sequence<TExpression> m_body;
};
template<class TExpression>
class Declaration
{
public:
    std::indirect<TExpression> m_typeExpression;
    Literal m_name;
public:

    const TExpression& GetTypeExpression() const
    {
        return *m_typeExpression;
    }

    const Literal& GetName() const
    {
        return m_name;
    }


    std::wstring ToString() const;
};


template<class TExpression> class UnorderedCollection
{
public :
    UnorderedCollection();

    std::wstring ToString() const;

    const std::vector<TExpression>& GetCollection() const;

private:
    std::vector<TExpression> m_collection;
};

template<typename TExpression> class Invocation
{
public:
    Invocation(std::indirect<TExpression> lit, Sequence<TExpression> seq);

    std::wstring ToString() const;

    const TExpression& GetLiteral() const;
    const Sequence<TExpression>& GetSequence() const;

private:
    std::indirect<TExpression> m_literal;
    Sequence<TExpression> m_invocables;

};
class ExpressionHole
{
public:
    std::wstring ToString() const;
};


template<class TT>
class ExpressionClumb
{
public:
    explicit ExpressionClumb(std::vector<TT> m);
    std::wstring ToString() const;


public:
    std::vector<TT> m_exprs;
};

template<class TT>
class HIfExpression
{
public:

    explicit HIfExpression(std::indirect<TT> mif, std::indirect<TT> body);
    std::wstring ToString() const;


public:
    std::indirect<TT> m_if;
    std::indirect<TT> m_body;
};

class IExpression : public std::OneOf
                    <Sequence<IExpression>,
                     FunctionLiteral<IExpression>,
                     Declaration<IExpression>,
                     UnorderedCollection<IExpression>,
                     Invocation<IExpression>,
                     ExpressionHole,
                     Literal,
                     HIfExpression<IExpression>,
                     ExpressionClumb<IExpression>>
{
public:
    using std::OneOf<Sequence<IExpression>,
                       FunctionLiteral<IExpression>,
                       Declaration<IExpression>,
                       UnorderedCollection<IExpression>,
                       Invocation<IExpression>,
                       ExpressionHole,
                       Literal,
                       HIfExpression<IExpression>,
                       ExpressionClumb<IExpression>>::OneOf;

    std::wstring ToString() const
    {
        return this->Invoke([](const auto& p) {return p.ToString(); });
    }
    static std::uint32_t Count(std::span<const IExpression> s)
    {
        std::uint32_t c = 0;
        for (const auto& ss : s)
        {
            c += ss.GetErrorCount();
        }
        return c;
    }

    std::uint32_t GetErrorCount() const
    {
        if (Is<ExpressionHole>())
            return 1;

        if (const auto* const p = As<ExpressionClumb<IExpression>>())
            return 1;

        if (const auto* const p = As<Sequence<IExpression>>())
            return Count(p->GetSequence());

        if (const auto* const p = As<FunctionLiteral<IExpression>>())
            return IExpression(p->GetBody()).GetErrorCount() + IExpression(p->GetArgs()).GetErrorCount();

        if (const auto* const p = As<Declaration<IExpression>>())
            return IExpression(p->GetName()).GetErrorCount() + IExpression(p->GetTypeExpression()).GetErrorCount();

        if (const auto* const p = As<UnorderedCollection<IExpression>>())
            return Count(p->GetCollection());

        if (const auto* const p = As<Invocation<IExpression>>())
            return IExpression(p->GetLiteral()).GetErrorCount() +IExpression(p->GetSequence()).GetErrorCount();

        if (const auto* const p = As<Literal>())
            return 0;
        
        if (const auto* const p = As<HIfExpression<IExpression>>())
            return p->m_body->GetErrorCount() + p->m_if->GetErrorCount();

        throw std::exception();
    }
};






class SingleExpressionOrMany : std::variant<IExpression, std::span<const IExpression>>
{
public:
    using TSingleExpression = IExpression;
    using TMany = std::span<const IExpression>;

    bool IsSingle() const
    {
        return std::holds_alternative<TSingleExpression>(*this);
    }

    bool IsSpan() const
    {
        return std::holds_alternative<TMany>(*this);
    }

    std::span<const IExpression> AsSpan()
    {
        return std::get<TMany>(*this);
    }

    IExpression& AsSingle()
    {
        return std::get<TSingleExpression>(*this);
    }

    std::span<const IExpression> ToSpan()
    {
        if (IsSingle())
            return std::span(&AsSingle(), 1);

        return AsSpan();
    }

private:
    using std::variant<IExpression, std::span<const IExpression>>::variant;

public:

    static SingleExpressionOrMany FromSingle(IExpression p)
    {
        return { std::move(p) };
    }

    static SingleExpressionOrMany FromMany(std::span<const IExpression> m)
    {
        return { m };
    }



};
class SegmentedOrWhole : std::variant<std::span<const IExpression>, std::tuple<std::span<const IExpression>, std::span<const IExpression>>>
{
public:
    bool IsSegmented() const
    {
        return std::holds_alternative<std::tuple<std::span<const IExpression>, std::span<const IExpression>>>(*this);
    }

    bool IsWhole() const
    {
        return std::holds_alternative<std::span<const IExpression>>(*this);
    }

    std::span<const IExpression> AsWhole()
    {
        return std::get<std::span<const IExpression>>(*this);
    }

    std::tuple<std::span<const IExpression>, std::span<const IExpression>> AsSegmented()
    {
        return std::get< std::tuple<std::span<const IExpression>, std::span<const IExpression>>>(*this);
    };


private:
    using std::variant<std::span<const IExpression>, std::tuple<std::span<const IExpression>, std::span<const IExpression>>>::variant;

public:	
    static SegmentedOrWhole FromSegmented(std::span<const IExpression> one, std::span<const IExpression> two)
    {
        return SegmentedOrWhole(std::tuple(one, two));
    }

    static SegmentedOrWhole FromWhole(std::span<const IExpression> all)
    {
        return SegmentedOrWhole(all);
    }

};


using TRestAndPostfix = std::tuple<std::span<const IExpression>, IExpression>;
using TPrefixAndRest = std::tuple<std::span<const IExpression>, IExpression>;
using TAll = std::span<const IExpression>;
using FnNodeReduction = std::function<IExpression(std::span<const IExpression>)>;
using FnSelectNode = std::function<bool(const IExpression&)>;

static std::vector<SingleExpressionOrMany> SplitInfix(std::span<const IExpression> nodes, FnSelectNode fnIf);
static SegmentedOrWhole SplitPostfix(std::span<const IExpression> nodes, FnSelectNode fnIf);
static SegmentedOrWhole SplitPrefix(const std::span<const IExpression> nodes, FnSelectNode fnIf);



class Hierarchy
{

public:

static IExpression FoldRight(std::span<SingleExpressionOrMany> parts,FnNodeReduction continuation);
static std::vector<SingleExpressionOrMany> SplitInfix(std::span<const IExpression> nodes, FnSelectNode fnIf);

static std::vector<std::span<const IExpression>> SplitPostfix(const std::span<const IExpression> nodes, FnSelectNode fnIf);
static std::vector<std::span<const IExpression>> SplitPrefix(const std::span<const IExpression> nodes, FnSelectNode fnIf);

static IExpression FoldLeft(std::span<SingleExpressionOrMany> parts, FnNodeReduction continuation);
static IExpression AssemblePostfix(std::span<std::span<const IExpression>> ops ,FnNodeReduction continuation);
static IExpression AssembleDeclaration(std::span<std::span<const IExpression>> all, FnNodeReduction continuation);
static IExpression AssemblePrefix(std::span<std::span<const IExpression>> ops,  FnNodeReduction continuation);
static IExpression HierarchyBottom(std::span<const IExpression> span);
static IExpression HierarchyT2(const std::span<const IExpression> nodes);
static IExpression HierarchyT1(const std::span<const IExpression> nodes);
static IExpression Hierarchy7(const std::span<const IExpression> nodes);
static IExpression Hierarchy6(const std::span<const IExpression> nodes);
static IExpression Hierarchy5(const std::span<const IExpression> nodes);
static IExpression Hierarchy4(const std::span<const IExpression> nodes);
static IExpression Hierarchy3(const std::span<const IExpression> nodes);
static IExpression Hierarchy2(const std::span<const IExpression> nodes);
static IExpression Hierarchy1(const std::span<const IExpression> nodes);
static IExpression Hierarchy0(const std::span<const IExpression> nodes);
static IExpression BuildHierarchy(std::span<const IExpression> elements);

};


class Precedences
{
public:

    static IExpression BuildHierarchy(std::wstring_view string);
    static Sequence<IExpression> FromPreParser(const HssListExpression<HssExpression>& value);
    static IExpression FromPreParser(const HssExpression& expression);;
    static IExpression FromPreParser(const HssLeafExpression<HssExpression>& leafExpr);
    static Sequence<IExpression> FromPreParser(const HssBlockExpression<HssExpression>& value);
    static Sequence<IExpression> FromPreParser(const HssTupleExpression<HssExpression>& value);
    static Sequence<IExpression> FromPreParser(const HssDependentExpression<HssExpression>& value);
    static FunctionLiteral<IExpression> FromPreParser(const HssLambdaExpression<HssExpression>& value);
    static HIfExpression<IExpression> FromPreParser(const HssIfExpression<HssExpression>& value);
    static Literal FromPreParser(const HssValue& value);

    static std::wstring ToString(const IExpression& root);
};

