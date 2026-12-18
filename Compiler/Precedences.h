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

using xtd::SourceRange;

class Identifier final : public std::wstring
{
    using std::wstring::wstring;
    xtd::SourceRange m_souceRange{};

public:
    xtd::SourceRange GetSourceRange() const
    {
        return m_souceRange;
    }

    std::generator<const xtd::SourceRange&> EnumerateSubRanges() const
    {
        co_yield m_souceRange;
    }

    Identifier WithSourceRange(xtd::SourceRange r)
    {
        auto c = *this;
        c.m_souceRange = r;
        return c;
    }

    void GatherHighlights(Out& out) const
    {
        return;
    }

};
class InfixPlusOperator final
{
public:

    SourceRange m_souceRange;
    SourceRange GetSourceRange() const
    {
        return m_souceRange;
    }
    InfixPlusOperator WithSourceRange(xtd::SourceRange r)
    {
        auto c = *this;
        c.m_souceRange = r;
        return c;
    }
};
class InfixMinusOperator final
{
public:

    SourceRange m_souceRange;
    SourceRange GetSourceRange() const
    {
        return m_souceRange;
    }
    InfixMinusOperator WithSourceRange(xtd::SourceRange r)
    {
        auto c = *this;
        c.m_souceRange = r;
        return c;
    }
};
class InfixMultOperator final
{
public:

    SourceRange m_souceRange;
    SourceRange GetSourceRange() const
    {
        return m_souceRange;
    }
    InfixMultOperator WithSourceRange(xtd::SourceRange r)
    {
        auto c = *this;
        c.m_souceRange = r;
        return c;
    }
};
class InfixDivOperator final
{
public:

    SourceRange m_souceRange;
    SourceRange GetSourceRange() const
    {
        return m_souceRange;
    }
    InfixDivOperator WithSourceRange(xtd::SourceRange r)
    {
        auto c = *this;
        c.m_souceRange = r;
        return c;
    }
};
class InfixAssignOperator final
{
public:

    SourceRange m_souceRange;
    SourceRange GetSourceRange() const
    {
        return m_souceRange;
    }
    InfixAssignOperator WithSourceRange(xtd::SourceRange r)
    {
        auto c = *this;
        c.m_souceRange = r;
        return c;
    }

};
class InfixDotOperator final
{
public:

    SourceRange m_souceRange;
    SourceRange GetSourceRange() const
    {
        return m_souceRange;
    }
    InfixDotOperator WithSourceRange(xtd::SourceRange r)
    {
        auto c = *this;
        c.m_souceRange = r;
        return c;
    }

};
class InfixAsOperator final
{
public:

    SourceRange m_souceRange;
    SourceRange GetSourceRange() const
    {
        return m_souceRange;
    }
    InfixAsOperator WithSourceRange(xtd::SourceRange r)
    {
        auto c = *this;
        c.m_souceRange = r;
        return c;
    }

};
class InfixWithOperator final
{
public:

    SourceRange m_souceRange;
    SourceRange GetSourceRange() const
    {
        return m_souceRange;
    }
    InfixWithOperator  WithSourceRange(xtd::SourceRange r)
    {
        auto c = *this;
        c.m_souceRange = r;
        return c;
    }


};

class ValueOperator : public xtd::OneOf<InfixPlusOperator,
                                        InfixMinusOperator,
                                        InfixMultOperator,
                                        InfixDivOperator,
                                        InfixAssignOperator,
                                        InfixDotOperator,
                                        InfixAsOperator,
                                        InfixWithOperator>
{
    public:
        using xtd::OneOf<InfixPlusOperator,
                         InfixMinusOperator,
                         InfixMultOperator,
                         InfixDivOperator,
                         InfixAssignOperator,
                         InfixDotOperator,
                         InfixAsOperator,
                         InfixWithOperator>::OneOf;

    std::generator<const xtd::SourceRange&> EnumerateSubRanges() const
    {
        const auto range = Invoke([](const auto& t) {return t.m_souceRange; });
        co_yield range;
    }

    void GatherHighlights(Out& d) const
    {
        return;
    }

};

class ConstPrefixOperator final
{
public:

    SourceRange m_souceRange;
    SourceRange GetSourceRange() const
    {
        return m_souceRange;
    }
    ConstPrefixOperator WithSourceRange(xtd::SourceRange r)
    {
        auto c = *this;
        c.m_souceRange = r;
        return c;
    }
};

class MaybePrefixOperator final
{
public:

    SourceRange m_souceRange;
    SourceRange GetSourceRange() const
    {
        return m_souceRange;
    }
    MaybePrefixOperator WithSourceRange(xtd::SourceRange r)
    {
        auto c = *this;
        c.m_souceRange = r;
        return c;
    }

};
class OrTypeInfixOperator final
{
public:

    SourceRange m_souceRange;
    SourceRange GetSourceRange() const
    {
        return m_souceRange;
    }
    OrTypeInfixOperator WithSourceRange(xtd::SourceRange r)
    {
        auto c = *this;
        c.m_souceRange = r;
        return c;
    }
};

class AndTypeInfixOperator final
{
public:

    SourceRange m_souceRange;
    SourceRange GetSourceRange() const
    {
        return m_souceRange;
    }
    AndTypeInfixOperator WithSourceRange(xtd::SourceRange r)
    {
        auto c = *this;
        c.m_souceRange = r;
        return c;
    }
};

class AccessTypeInfixOperator final
{
public:
    SourceRange m_souceRange;
    SourceRange GetSourceRange() const
    {
        return m_souceRange;
    }
    AccessTypeInfixOperator WithSourceRange(xtd::SourceRange r)
    {
        auto c = *this;
        c.m_souceRange = r;
        return c;
    }
};

class TypeOperator final : public xtd::OneOf<ConstPrefixOperator, MaybePrefixOperator, OrTypeInfixOperator, AndTypeInfixOperator, AccessTypeInfixOperator>
{
public:
    using xtd::OneOf<ConstPrefixOperator, MaybePrefixOperator, OrTypeInfixOperator, AndTypeInfixOperator, AccessTypeInfixOperator>::OneOf;

    SourceRange GetSourceRange() const
    {
        return Invoke([](const auto& b){return b.GetSourceRange();});
    }

    std::generator<const xtd::SourceRange&> EnumerateSubRanges() const
    {
        const auto range = GetSourceRange();
        co_yield range;
    }


    void GatherHighlights(Out& out) const
    {
        out.AddHighlight(Highlight::Empty().WithLocation(GetSourceRange()).WithColor(COL_CompileTimeOperator));
    }
};

class HOperator : public xtd::OneOf<ValueOperator,TypeOperator>
{
public:
    using xtd::OneOf<ValueOperator, TypeOperator>::OneOf;
    
    void GatherHighlights(Out& w) const
    {
        Invoke([&](const auto& d) {d.GatherHighlights(w); });
    }
    std::generator<const xtd::SourceRange&> EnumerateSubRanges() const
    {
        co_yield std::ranges::elements_of(Invoke([](const auto& p) -> std::generator<const xtd::SourceRange&>
            {
                co_yield std::ranges::elements_of(p.EnumerateSubRanges());
            }));
    }
};

class NumericLiteral final
{
public:
    std::wstring m_digits;
    xtd::SourceRange m_sourceRange;

    xtd::SourceRange GetSourceRange() const
    {
        return m_sourceRange;
    }

    std::generator<const xtd::SourceRange&> EnumerateSubRanges() const
    {
        co_yield m_sourceRange;
    }

    void GatherHighlights(Out& out) const
    {
        // Already highlighted by the tokenizer.
    }
};

class Literal : public xtd::OneOf<Identifier, HOperator, NumericLiteral>
{
public:
    using xtd::OneOf<Identifier, HOperator, NumericLiteral>::OneOf;
    std::wstring ToString() const;
    
    std::generator<const xtd::SourceRange&> EnumerateSubRanges() const
    {
        co_yield std::ranges::elements_of(Invoke([](const auto& p) -> std::generator<const xtd::SourceRange&>
            {
                co_yield std::ranges::elements_of(p.EnumerateSubRanges());
            }));
    }

    void GatherHighlights(Out& out) const
    {
        Invoke([&](const auto& w) {w.GatherHighlights(out);});
    }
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

    std::generator<const xtd::SourceRange&> EnumerateSubRanges() const
    {
        for (const auto& r : m_sequence)
        {
            co_yield std::ranges::elements_of(r.EnumerateSubRanges());
        }
    }

    void GatherHighlights(Out& out) const
    {
        for (const auto& r : m_sequence)
        {
            r.GatherHighlights(out);
        }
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
    
    std::generator<const xtd::SourceRange&> EnumerateSubRanges() const
    {
        co_yield std::ranges::elements_of(m_args.EnumerateSubRanges());
        co_yield std::ranges::elements_of(m_body.EnumerateSubRanges());
    }

    void GatherHighlights(Out& out) const
    {
        m_args.GatherHighlights(out);
        m_body.GatherHighlights(out);
    }

private:
    Sequence<TExpression> m_args;
    Sequence<TExpression> m_body;
};
template<class TExpression>
class Declaration
{
public:
    xtd::indirect<TExpression> m_typeExpression;
    Literal m_name;
public:
    Declaration(xtd::indirect<TExpression> type, Literal name)
        : m_typeExpression(std::move(type))
        , m_name(name)
    {
    }

    const TExpression& GetTypeExpression() const
    {
        return *m_typeExpression;
    }

    const Literal& GetName() const
    {
        return m_name;
    }

    std::generator<const xtd::SourceRange&> EnumerateSubRanges() const
    {
        co_yield std::ranges::elements_of(m_typeExpression->EnumerateSubRanges());
        co_yield std::ranges::elements_of(m_name.EnumerateSubRanges());
    }

    void GatherHighlights(Out& out) const
    {
        m_typeExpression->GatherHighlights(out);
    }

    std::wstring ToString() const;
};


template<class TExpression> class UnorderedCollection
{
public :
    UnorderedCollection();

    std::wstring ToString() const;

    const std::vector<TExpression>& GetCollection() const;
    std::generator<const xtd::SourceRange&> EnumerateSubRanges() const
    {
        for (const auto& r : m_collection)
        {
            co_yield std::ranges::elements_of(r.EnumerateSubRanges());
        }
    }

    void GatherHighlights(Out& out) const
    {
        for (const auto& r : m_collection)
        {
            r.GatherHighlights(out);
        }
    }

private:
    std::vector<TExpression> m_collection;
};

template<typename TExpression> class Invocation
{
public:
    Invocation(xtd::indirect<TExpression> lit, Sequence<TExpression> seq);

    std::wstring ToString() const;

    const TExpression& GetLiteral() const;
    const Sequence<TExpression>& GetSequence() const;

    std::generator<const xtd::SourceRange&> EnumerateSubRanges() const
    {
        co_yield std::ranges::elements_of(m_literal->EnumerateSubRanges());
        co_yield std::ranges::elements_of(m_invocables.EnumerateSubRanges());
    }

    void GatherHighlights(Out& out) const
    {
        m_literal->GatherHighlights(out);
        m_invocables.GatherHighlights(out);
    }

private:
    xtd::indirect<TExpression> m_literal;
    Sequence<TExpression> m_invocables;

};
class ExpressionHole
{
    SourceRange m_sourceRange;

public:
    
    std::generator<const xtd::SourceRange&> EnumerateSubRanges() const
    {
        co_yield m_sourceRange;
    }

    void GatherHighlights(Out& out) const
    {
        out.AddLowlight(Lowlight::Empty().WithLocation(m_sourceRange).WithColor(COL_BACKERROR));
    }

    std::wstring ToString() const;
};


template<class TT>
class ExpressionClumb
{
public:
    explicit ExpressionClumb(std::vector<TT> m);
    std::wstring ToString() const;

    std::generator<const xtd::SourceRange&> EnumerateSubRanges() const
    {
        for (const auto& r : m_exprs)
        {
            co_yield std::ranges::elements_of(r.EnumerateSubRanges());
        }
    }

    void GatherHighlights(Out& out) const
    {
        for (const auto& s : EnumerateSubRanges())
        {
            out.AddLowlight(Lowlight::Empty().WithLocation(s).WithColor(COL_BACKERROR));
        }

        for (const auto& tan : m_exprs)
        {
            tan.GatherHighlights(out);
        }
    }


public:
    std::vector<TT> m_exprs;
};

template<class TT>
class HIfExpression
{
public:

    explicit HIfExpression(xtd::indirect<TT> mif, xtd::indirect<TT> body);
    std::wstring ToString() const;

    std::generator<const xtd::SourceRange&> EnumerateSubRanges() const
    {
        co_yield std::ranges::elements_of(m_if->EnumerateSubRanges());
        co_yield std::ranges::elements_of(m_body->EnumerateSubRanges());
    }

    void GatherHighlights(Out& out) const
    {
        m_if->GatherHighlights(out);
        m_body->GatherHighlights(out);

    }
public:
    xtd::indirect<TT> m_if;
    xtd::indirect<TT> m_body;
};

class IExpression : public xtd::OneOf
                    <Sequence<IExpression>,
                     FunctionLiteral<IExpression>,
                     Declaration<IExpression>,
                     UnorderedCollection<IExpression>,
                     Invocation<IExpression>,
                     ExpressionHole,Literal,
                     HIfExpression<IExpression>,
                     ExpressionClumb<IExpression>>
{
public:
    using xtd::OneOf<Sequence<IExpression>,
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

    std::generator<const xtd::SourceRange&> EnumerateSubRanges() const
    {
        co_yield std::ranges::elements_of(Invoke([](const auto& p) -> std::generator<const xtd::SourceRange&>
            {
                co_yield std::ranges::elements_of(p.EnumerateSubRanges());
            }));
    }

    void GatherHighlights(Out& out) const
    {
        Invoke([&](const auto& s) {s.GatherHighlights(out); });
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
    static IExpression BuildHierarchy(Expression string);
    static IExpression BuildHierarchy(File f);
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

