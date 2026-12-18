#include "Precedences.h"
#include <ranges>


std::wstring Literal::ToString() const
{
    return L"literal";
}

std::vector<SingleExpressionOrMany> Hierarchy::SplitInfix(std::span<const IExpression> nodes, FnSelectNode fnIf)
{
    std::vector<SingleExpressionOrMany> result;
    std::size_t start = 0;

    for (const auto i : std::views::iota(0u, nodes.size()))
    {
        if (not fnIf(nodes[i]))
            continue;

        result.push_back(SingleExpressionOrMany{ nodes.subspan(start, i - start) });
        result.push_back(SingleExpressionOrMany{ nodes[i] });
        start = i + 1;
    }

    result.push_back(SingleExpressionOrMany{ nodes.subspan(start) });
    return result;
}

std::vector<std::span<const IExpression>> Hierarchy::SplitPostfix(const std::span<const IExpression> nodes, FnSelectNode fnIf)
{
    std::vector<std::span<const IExpression>> result;

    for (const auto& s : nodes | std::views::reverse)
    {
        if (fnIf(s))
        {
            result.push_back(std::span(&s, 1));
            continue;
        }
        break;
    }

    if (result.empty())
        return std::vector{ nodes };

    if (&result.back().front() == &nodes.front())
        return result;

    result.push_back(std::span(nodes.data(), &result.back().front() - nodes.data()));
    std::reverse(result.begin(), result.end());

    return result;
}

std::vector<std::span<const IExpression>> Hierarchy::SplitPrefix(const std::span<const IExpression> nodes, FnSelectNode fnIf)
{
    std::vector<std::span<const IExpression>> result;

    for (const auto& s : nodes)
    {
        if (fnIf(s))
        {
            result.push_back(std::span(&s, 1));
            continue;
        }
        break;
    }

    if (result.empty())
        return std::vector{ nodes };

    if (&result.back().back() == &nodes.back())
        return result;

    result.push_back(std::span(result.back().data() + 1, &nodes.back() - result.back().data() ));
    return result;
}

IExpression Hierarchy::FoldLeft(std::span<SingleExpressionOrMany> parts, FnNodeReduction continuation)
{
    if (parts.size() == 1)
    {
        auto& single = parts[0];

        if (single.IsSingle())
            return continuation(SingleExpressionOrMany::TMany(&single.AsSingle(), 1));

        return continuation(single.AsSpan());
    }

    auto& operand = parts[0];
    auto& operantor = parts[1];

    auto lit = continuation(operantor.ToSpan());

    auto sequence = Sequence<IExpression>::From(continuation(operand.ToSpan()),FoldLeft(parts.subspan(2), continuation));

    return Invocation<IExpression>(xtd::indirect<IExpression>::FromValue(lit), std::move(sequence));
}

IExpression Hierarchy::FoldRight(const std::span<SingleExpressionOrMany> parts, FnNodeReduction continuation)
{

    if (parts.size() == 1)
    {
        auto& single = parts[0];

        if (single.IsSingle())
            return continuation(SingleExpressionOrMany::TMany(&single.AsSingle(), 1));
    
        return continuation(single.AsSpan());
    }

    auto operand = continuation(parts[0].ToSpan());
    auto& operantor = parts[1];
    auto& literal = operantor.AsSingle();

    auto rest = parts[2].AsSpan();

    auto sequence = Sequence<IExpression>::From(std::move(operand), FoldLeft(parts.subspan(2), continuation));

    return Invocation(xtd::indirect<IExpression>::FromValue(literal), std::move(sequence));

}

IExpression Hierarchy::AssemblePostfix(std::span<std::span<const IExpression>> all, FnNodeReduction continuation)
{
    if (all.size() == 1)
        return continuation(all[0]);

    auto literal = AssemblePostfix(all.subspan(0, all.size() - 1), continuation);
    auto sequence = Sequence<IExpression>::FromSingle(continuation(all.back()));

    return Invocation<IExpression>(xtd::indirect<IExpression>::FromValue(literal), std::move(sequence));
}

IExpression Hierarchy::AssembleDeclaration(std::span<std::span<const IExpression>>  all, FnNodeReduction continuation)
{
    if (all.size() == 1)
        return continuation(all[0]);

    auto literal = continuation(all[1]);
    auto sequence = Sequence<IExpression>::FromSingle(continuation(all[0]));

    return IExpression(Declaration<IExpression>(xtd::indirect<IExpression>::FromValue(std::move(sequence)),*literal.As<Literal>()));
}

IExpression Hierarchy::AssemblePrefix(std::span<std::span<const IExpression>> all, FnNodeReduction continuation)
{
    if (all.size() == 1)
        return continuation(all[0]);

    auto literal = AssemblePrefix(all.subspan(1, all.size() - 1), continuation);
    auto sequence = Sequence<IExpression>::FromSingle(continuation(all.front()));

    return Invocation<IExpression>(xtd::indirect<IExpression>::FromValue(literal), std::move(sequence));
}

IExpression Hierarchy::HierarchyBottom(std::span<const IExpression> span)
{
    if (span.empty())
        return ExpressionHole();

    if(span.size() != 1)
        return ExpressionClumb<IExpression>(span | std::ranges::to<std::vector<IExpression>>());

    return span.front();
}

IExpression Hierarchy::HierarchyT2(const std::span<const IExpression> nodes)
{
    auto parts = SplitPrefix(nodes,&IExpression::Is<Literal, HOperator, TypeOperator, xtd::TypeCollection<ConstPrefixOperator, MaybePrefixOperator>>);
    return AssemblePrefix(parts, &HierarchyBottom);
}

IExpression Hierarchy::HierarchyT1(const std::span<const IExpression> nodes)
{
    auto parts = SplitInfix(nodes, &IExpression::Is<Literal, HOperator,TypeOperator, xtd::TypeCollection<AndTypeInfixOperator,OrTypeInfixOperator>>);
    return FoldRight(parts, &HierarchyT2);
}

IExpression Hierarchy::Hierarchy7(const std::span<const IExpression> nodes)
{
    auto parts = SplitPostfix(nodes, &IExpression::Is<Sequence<IExpression>>);
    return AssemblePostfix(parts, &HierarchyT1);
}

IExpression Hierarchy::Hierarchy6(const std::span<const IExpression> nodes)
{
    // Declaration
    auto parts = SplitPostfix(nodes, [fdim = false](const IExpression& z) mutable {if (fdim) return false; fdim = true;return z.Is<Literal, Identifier>();});

    auto w = AssembleDeclaration(parts, &Hierarchy7);

    if (w.GetErrorCount() == 0)
        return w;

    return Hierarchy7(nodes);
}

IExpression Hierarchy::Hierarchy5(const std::span<const IExpression> nodes)
{
    auto parts = SplitInfix(nodes, &IExpression::Is<Literal,HOperator,ValueOperator>);
    return FoldRight(parts, &Hierarchy6);
}

IExpression Hierarchy::Hierarchy4(const std::span<const IExpression> nodes)
{
    auto parts = SplitInfix(nodes, &IExpression::Is<Literal,HOperator,TypeOperator,AccessTypeInfixOperator>);
    return FoldRight(parts, &Hierarchy5);
}

IExpression Hierarchy::Hierarchy3(const std::span<const IExpression> nodes)
{
    auto parts = SplitInfix(nodes, &IExpression::Is<Literal,HOperator,ValueOperator,InfixAsOperator>);
    return FoldRight(parts, &Hierarchy4);
}

IExpression Hierarchy::Hierarchy2(const std::span<const IExpression> nodes)
{
    // * /
    auto parts = SplitInfix(nodes, &IExpression::Is<Literal,HOperator,ValueOperator,xtd::TypeCollection<InfixMultOperator, InfixDivOperator>>);
    return FoldRight(parts, Hierarchy3);
}

IExpression Hierarchy::Hierarchy1(const std::span<const IExpression> nodes)
{
    // + -
    auto parts = SplitInfix(nodes,  &IExpression::Is<Literal,HOperator,ValueOperator, xtd::TypeCollection<InfixPlusOperator, InfixDivOperator>>);
    return FoldRight(parts, &Hierarchy2);
}

IExpression Hierarchy::Hierarchy0(const std::span<const IExpression> nodes)
{
    // = ??
    auto parts = SplitInfix(nodes, &IExpression::Is<Literal,HOperator,ValueOperator, InfixAssignOperator>);
    return FoldLeft(parts, &Hierarchy1);
}

IExpression Hierarchy::BuildHierarchy(std::span<const IExpression> elements)
{
    return Hierarchy0(elements);
}

IExpression Precedences::FromPreParser(const HssExpression& expression)
{
    if (expression.m_expressions.empty())
        return ExpressionHole();

    if (expression.m_expressions.size() == 1)
        return Precedences::FromPreParser(expression.m_expressions.front());

    auto elements = expression.m_expressions
                    | std::views::transform([](const HssLeafExpression<HssExpression>& leaf){return Precedences::FromPreParser(leaf);})
                    | std::ranges::to<std::vector>();

    return Hierarchy::BuildHierarchy(elements);
}

IExpression Precedences::FromPreParser(const HssLeafExpression<HssExpression>& leafExpr)
{
    return leafExpr.Invoke([](auto&& r) -> IExpression
           {
                return FromPreParser(r);
           });
}

Literal Precedences::FromPreParser(const HssValue& value)
{
    
    if (const auto* n = value.m_value.As<Numeric>())
        return NumericLiteral{n->m_digits,n->GetSourceRange()};
   
    if (const Name* m = value.m_value.As<Name>())
        return Identifier(*m).WithSourceRange(m->GetSourceRange());

    if (const Operator* o = value.m_value.As<Operator>())
    {
        if (auto* as = o->As<OperatorAs>())
            return HOperator(ValueOperator(InfixAsOperator().WithSourceRange(as->GetSourceRange())));
        
        if (auto* dot = o->As<OperatorDot>())
            return HOperator(ValueOperator(InfixDotOperator().WithSourceRange(dot->GetSourceRange())));

        if (auto* dot = o->As<OperatorAccess>())
            return HOperator(TypeOperator(AccessTypeInfixOperator().WithSourceRange(dot->GetSourceRange())));

        if (auto* dot = o->As<OperatorImpl>())
            return HOperator(); // ?? 

        if (auto* dot = o->As<OperatorMaybe>())
            return HOperator(TypeOperator(MaybePrefixOperator().WithSourceRange(dot->GetSourceRange())));

        if (auto* dot = o->As<OperatorEval>())
            return HOperator();

        if (auto* dot = o->As<OperatorWith>())
            return HOperator(ValueOperator(InfixWithOperator().WithSourceRange(dot->GetSourceRange())));

        if (auto* dot = o->As<OperatorAssign>())
            return HOperator(ValueOperator(InfixAssignOperator().WithSourceRange(dot->GetSourceRange())));

        if (auto* dot = o->As<OperatorTrash>())
            return HOperator(ValueOperator());

        if (auto* dot = o->As<OperatorPlus>())
            return HOperator(ValueOperator(InfixPlusOperator().WithSourceRange(dot->GetSourceRange())));

        if (auto* dot = o->As<OperatorMinus>())
            return HOperator(ValueOperator(InfixMinusOperator().WithSourceRange(dot->GetSourceRange())));

        if (auto* dot = o->As<OperatorMult>())
            return HOperator(ValueOperator(InfixMultOperator().WithSourceRange(dot->GetSourceRange())));

        if (auto* dot = o->As<OperatorDiv>())
            return HOperator(ValueOperator(InfixDivOperator().WithSourceRange(dot->GetSourceRange())));

        if (auto* dot = o->As<OperatorOr>())
            return HOperator(TypeOperator(OrTypeInfixOperator().WithSourceRange(dot->GetSourceRange())));

        if (auto* dot = o->As<OperatorAnd>())
            return HOperator(TypeOperator(AndTypeInfixOperator().WithSourceRange(dot->GetSourceRange())));

    }

    throw std::exception();
}

Sequence<IExpression> Precedences::FromPreParser(const HssListExpression<HssExpression>& value)
{
    auto result = value.m_expression | std::views::transform([](auto&& v){return Precedences::FromPreParser(v);}) | std::ranges::to<std::vector>();
    return Sequence<IExpression>::FromMany(std::move(result));
}

Sequence<IExpression> Precedences::FromPreParser(const HssBlockExpression<HssExpression>& value)
{
    auto result = value.m_entries | std::views::transform([](auto&& v) {return Precedences::FromPreParser(v); }) | std::ranges::to<std::vector>();
    return Sequence<IExpression>::FromMany(std::move(result));
}

Sequence<IExpression> Precedences::FromPreParser(const HssTupleExpression<HssExpression>& value)
{
    auto result = value.m_entries | std::views::transform([](auto&& v) {return Precedences::FromPreParser(v); }) | std::ranges::to<std::vector>();
    return Sequence<IExpression>::FromMany(std::move(result));
}

Sequence<IExpression> Precedences::FromPreParser(const HssDependentExpression<HssExpression>& value)
{
    auto result = value.m_entries | std::views::transform([](auto&& v) {return Precedences::FromPreParser(v); }) | std::ranges::to<std::vector>();
    return Sequence<IExpression>::FromMany(std::move(result));
}

FunctionLiteral<IExpression> Precedences::FromPreParser(const HssLambdaExpression<HssExpression>& value)
{
    return FunctionLiteral<IExpression>(*Precedences::FromPreParser(value.m_args).As<Sequence<IExpression>>(),
                                        *Precedences::FromPreParser(value.m_result).As<Sequence<IExpression>>());
}

HIfExpression<IExpression> Precedences::FromPreParser(const HssIfExpression<HssExpression>& value)
{
    return HIfExpression<IExpression>(xtd::indirect<IExpression>::FromValue(IExpression(FromPreParser(value.condition))),
                                      xtd::indirect<IExpression>::FromValue(IExpression(FromPreParser(value.trueCase))));
}


std::wstring Declaration<IExpression>::ToString() const
{
    return std::wstring(L"Declaration<") + m_typeExpression->ToString() + L"," + m_name.ToString() + L">";
}

UnorderedCollection<IExpression>::UnorderedCollection()
{
}

std::wstring UnorderedCollection<IExpression>::ToString() const
{
    std::wstring r = L"Unordered<";
    for (const auto& item : m_collection)
    {
        r += item.ToString() + L",";
    }
    r += L">";
    return r;
}

template<>
const std::vector<IExpression>& UnorderedCollection<IExpression>::GetCollection() const
{
    return m_collection;
}

template<>
Invocation<IExpression>::Invocation(xtd::indirect<IExpression> lit, Sequence<IExpression> seq)
    : m_literal(std::move(lit))
    , m_invocables(std::move(seq))
{
}

std::wstring Invocation<IExpression>::ToString() const
{
    return std::wstring(L"Invocation<") + m_literal->ToString() + std::wstring(L",") + m_invocables.ToString() + std::wstring(L">");
}

template<>
const IExpression& Invocation<IExpression>::GetLiteral() const
{
    return *m_literal;
}

template<>
const Sequence<IExpression>& Invocation<IExpression>::GetSequence() const
{
    return m_invocables;
}

std::wstring ExpressionHole::ToString() const
{
    return L"HOLE";
}

IExpression Precedences::BuildHierarchy(std::wstring_view string)
{
    const auto optExpression = Structures::Parse(string);

    if (not optExpression)
        throw std::exception();

    PreParserSpan p(optExpression->m_elements);
    auto expr = HssExpression::Read(p);

    return Precedences::FromPreParser(*expr);
}


IExpression Precedences::BuildHierarchy(File f)
{
    auto expr = HssFile::Read(f);
    return Precedences::FromPreParser(*expr);
}

IExpression Precedences::BuildHierarchy(Expression expression)
{
    PreParserSpan p(expression.m_elements);
    auto expr = HssExpression::Read(p);
    return Precedences::FromPreParser(*expr);
}

std::wstring Precedences::ToString(const IExpression& root)
{
    return root.ToString();
}

template<>
const std::vector<IExpression>& Sequence<IExpression>::GetSequence() const
{
    return m_sequence;
}

std::wstring FunctionLiteral<IExpression>::ToString() const
{
    return L"funcdef<" + m_args.ToString() + m_body.ToString() + L">";
}

template<>
ExpressionClumb<IExpression>::ExpressionClumb(std::vector<IExpression> m)
    : m_exprs(std::move(m))
{

}

template<>
HIfExpression<IExpression>::HIfExpression(xtd::indirect<IExpression> mif, xtd::indirect<IExpression> body)
    : m_if(std::move(mif))
    , m_body(std::move(body))
{

}

template<class TT>
std::wstring HIfExpression<TT>::ToString() const
{
    return std::wstring(L"if") + m_if->ToString() + m_body->ToString();
}

template<class TT>
std::wstring ExpressionClumb<TT>::ToString() const
{
    return L"clump";
}

