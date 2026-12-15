#pragma once
#include "classes.h"
#include <algorithm>
#include <functional>
#include <generator>
#include <optional>
#include <ranges>
#include <stdexcept>
#include <string>
#include <string_view>
#include <type_traits>
#include <vector>
#include "ContextFreeSemantics.h"

namespace nsExpression
{


class Expression;

template<typename Self> using ExprGenerator = std::generator<std::conditional_t<std::is_const_v<Self>,const Expression&,Expression&>>;

class Declaration;
class empty_type
{
public:
    Expression* m_parent = nullptr;

    template<class TT>
    ExprGenerator<TT> GetChildren(this TT& self)
    {
        co_return;
    }

    Expression* GetParent() const {return m_parent;}
    void SetParent(Expression* parent){m_parent = parent;}

};
class unit_type
{
    public:
    Expression* m_parent = nullptr;

    template<class TT>
    ExprGenerator<TT> GetChildren(this TT& self)
    {
        co_return;
    }
    Expression* GetParent() const { return m_parent; }
    void SetParent(Expression* parent) { m_parent = parent; }
};

class type_type
{
    public:
    Expression* m_parent = nullptr;

    template<class TT>
    ExprGenerator<TT> GetChildren(this TT& self)
    {
        co_return;
    }
    Expression* GetParent() const { return m_parent; }
    void SetParent(Expression* parent) { m_parent = parent; }
};

class label_type
{
public:
    Expression* m_parent = nullptr;

    
    template<class TT>
    ExprGenerator<TT> GetChildren(this TT& self)
    {
        co_return;
    }
    Expression* GetParent() const { return m_parent; }
    void SetParent(Expression* parent) { m_parent = parent; }

};
class eref_type
{
    public:
    Expression* m_parent = nullptr;
    xtd::indirect<Expression> m_type;


    template<class TT>
    ExprGenerator<TT> GetChildren(this TT& self)
    {
        co_yield *self.m_type;
    }
    Expression* GetParent() const { return m_parent; }
    void SetParent(Expression* parent) { m_parent = parent; }
};
class borrowed_type
{
public:
    Expression* m_parent = nullptr;
    xtd::indirect<Expression> m_type;

    template<class TT>
    ExprGenerator<TT> GetChildren(this TT& self)
    {
        co_yield *self.m_type;
    }
    Expression* GetParent() const { return m_parent; }
    void SetParent(Expression* parent) { m_parent = parent; }
};
class tuple
{
public:
    Expression* m_parent = nullptr;
    std::vector<Expression> m_entries;
    static const Expression* GetEntryDeclaration(const Expression& entry);
    std::optional<std::string> GetEntryName(std::size_t index) const;
    const Expression* FindNamedEntry(std::string_view name) const;
    bool IsNamedTuple() const;
    bool IsTypeTuple() const;
    bool IsValueTuple() const;
    // Both layouts must already be reduced, fully named tuple types.
    std::vector<std::size_t> MatchNamedLayout(const tuple& layout) const;

    template<class TT>
    ExprGenerator<TT> GetChildren(this TT& self)
    {
        co_yield std::ranges::elements_of(self.m_entries);
    }
    Expression* GetParent() const { return m_parent; }
    void SetParent(Expression* parent) { m_parent = parent; }

};
class one_of
{
public:
    Expression* m_parent = nullptr;
    std::vector<Expression> m_entries;

    template<class TT>
    ExprGenerator<TT> GetChildren(this TT& self)
    {
        co_yield std::ranges::elements_of(self.m_entries);
    }
    Expression* GetParent() const { return m_parent; }
    void SetParent(Expression* parent) { m_parent = parent; }

};

class lambda_value
{
public:
    Expression* m_parent = nullptr;
    std::vector<Expression> m_parameters;
    xtd::indirect<Expression> m_returnType;
    std::vector<Expression> m_effects;
    xtd::indirect<Expression> m_body;
    std::vector<Expression> m_genericParameters;


    template<class TT>
    ExprGenerator<TT> GetChildren(this TT& self)
    {
        co_yield std::ranges::elements_of(self.m_genericParameters);
        co_yield std::ranges::elements_of(self.m_parameters);
        co_yield *self.m_returnType;
        co_yield std::ranges::elements_of(self.m_effects);
        co_yield *self.m_body;
    }
    Expression* GetParent() const { return m_parent; }
    void SetParent(Expression* parent) { m_parent = parent; }

};
class bit_type final
{
public:
    Expression* m_parent = nullptr;

    template<class TT>
    ExprGenerator<TT> GetChildren(this TT& self)
    {
        co_return;
    }
    Expression* GetParent() const { return m_parent; }
    void SetParent(Expression* parent) { m_parent = parent; }

};
class bit_value final
{
public:
    nsExpression::Expression* m_parent = nullptr;
    bool m_value = false;
    
    template<class TT>
    ExprGenerator<TT> GetChildren(this TT& self)
    {
        co_return;
    }
    Expression* GetParent() const { return m_parent; }
    void SetParent(Expression* parent) { m_parent = parent; }

};
class UntypedNumeric
{
public:
    nsExpression::Expression* m_parent = nullptr;
    std::wstring m_value;

    template<class TT>
    ExprGenerator<TT> GetChildren(this TT& self)
    {
        co_return;
    }
    Expression* GetParent() const { return m_parent; }
    void SetParent(Expression* parent) { m_parent = parent; }
};
class IntrinsicFunction final
{
public:
    enum class Type { Nand };

private:
    Expression* m_parent = nullptr;
    Type m_type;

public:
    explicit IntrinsicFunction(Type type)
        : m_type(type)
    {
    }

    Type GetType() const
    {
        return m_type;
    }

    template<class TT>
    ExprGenerator<TT> GetChildren(this TT& self)
    {
        co_return;
    }

    Expression* GetParent() const
    {
        return m_parent;
    }

    void SetParent(Expression* parent)
    {
        m_parent = parent;
    }
};

using TValueExpressionBase = xtd::OneOf<IntrinsicFunction,
                                        UntypedNumeric,
                                        bit_type, 
                                        bit_value,
                                        empty_type,
                                        unit_type,
                                        tuple,
                                        type_type,
                                        label_type,
                                        one_of,
                                        lambda_value, 
                                        eref_type,
                                        borrowed_type>;

class ValueExpression final : public TValueExpressionBase
{
    public:
    using TEmptyType = empty_type;
    using TUnitType = unit_type;
    using TTuple = tuple;
    using TU8Type = type_type;
    using TLabelType = label_type;
    using TOneOf = one_of;
    using TLambda = lambda_value;
    using TErefType = eref_type;
    using TBorrowedType = borrowed_type;
    
    using TValueExpressionBase::OneOf;
    bool IsTypeValue() const;
    bool IsConstEvalType() const;
    bool IsConstExprReduced() const;

    template<class TT>
    ExprGenerator<TT> GetChildren(this TT& self)
    {
        return self.Invoke([](auto& p) {return p.GetChildren(); });
    }

    Expression* GetParent() const
    {
        return Invoke([](const auto& value) { return value.GetParent(); });
    }

    void SetParent(Expression* parent)
    {
        Invoke([&](auto& value) { value.SetParent(parent); });
    }
};
class ReturnInvokation final
{
    Expression* m_parent = nullptr;
    xtd::indirect<Expression> m_returnExpression;

public:
    ReturnInvokation(xtd::indirect<Expression> r)
        : m_returnExpression(std::move(r))
    {
    }

    template<class TT>
    ExprGenerator<TT> GetChildren(this TT& self)
    {
        co_yield *self.m_returnExpression;
    }
    Expression* GetParent() const { return m_parent; }
    void SetParent(Expression* parent) { m_parent = parent; }
    template<class TT>
    auto& GetReturnExpression(this TT& self)
    {
        return *self.m_returnExpression;
    }

};
class TemplateInvokation final
{
      Expression* m_parent = nullptr;
      xtd::indirect<Expression> m_callable;
      std::vector<Expression> m_args;

public:
    TemplateInvokation(xtd::indirect<Expression> callable,std::vector<Expression> args)
        : m_callable(std::move(callable))
        , m_args(std::move(args))
    {

    }

    template<class TT>
    ExprGenerator<TT> GetChildren(this TT& self)
    {
        co_yield *self.m_callable;
        co_yield std::ranges::elements_of(self.m_args);
    }
    Expression* GetParent() const { return m_parent; }
    void SetParent(Expression* parent) { m_parent = parent; }

};
class NamedInvokation final
{
    Expression* m_parent = nullptr;
    xtd::indirect<Expression> m_callable;
    std::vector<Expression> m_args;

public:
    NamedInvokation(xtd::indirect<Expression> callable, std::vector<Expression> args)
        : m_callable(std::move(callable))
        , m_args(std::move(args))
    {

    }

    template<class TT>
    ExprGenerator<TT> GetChildren(this TT& self)
    {
        co_yield *self.m_callable;
        co_yield std::ranges::elements_of(self.m_args);
    }
    template<class TT>
    auto& GetCallable(this TT& self)
    {
        return *self.m_callable;
    }

    template<class TT>
    auto& GetArguments(this TT& self)
    {
        return self.m_args;
    }
    Expression* GetParent() const { return m_parent; }
    void SetParent(Expression* parent) { m_parent = parent; }

};
class NamespaceAccessInvokation final
{
    nsExpression::Expression* m_parent = nullptr;
    xtd::indirect<nsExpression::Expression> m_left;
    xtd::indirect<nsExpression::Expression> m_right;

public:
    NamespaceAccessInvokation(xtd::indirect<nsExpression::Expression> left, xtd::indirect<nsExpression::Expression> right)
        : m_left(std::move(left))
        , m_right(std::move(right))
    {
    }
    
    template<class TT>
    ExprGenerator<TT> GetChildren(this TT& self)
    {
        co_yield *self.m_left;
        co_yield *self.m_right;
    }
    Expression* GetParent() const { return m_parent; }
    void SetParent(Expression* parent) { m_parent = parent; }

};
class MemberLookupInvokation final
{
    Expression* m_parent = nullptr;
    xtd::indirect<Expression> m_left;
    xtd::indirect<Expression> m_right;

public:
    MemberLookupInvokation(xtd::indirect<Expression> left,xtd::indirect<Expression> right)
        : m_left(std::move(left))
        , m_right(std::move(right))
    {

    }

    template<class TT>
    auto& GetLeft(this TT& self)
    {
        return *self.m_left;
    }

    template<class TT>
    auto& GetRight(this TT& self)
    {
        return *self.m_right;
    }

    template<class TT>
    ExprGenerator<TT> GetChildren(this TT& self)
    {
        co_yield *self.m_left;
        co_yield *self.m_right;
    }

    Expression* GetParent() const { return m_parent; }
    void SetParent(Expression* parent) { m_parent = parent; }

};
class RuntimeUnaryOperatorInvokation final
{
public:
    enum class Type { Negation };
private:
    Expression* m_parent = nullptr;
    Type m_operator;
    xtd::indirect<Expression> m_operand;

public:
    RuntimeUnaryOperatorInvokation(Type m, xtd::indirect<Expression> e)
        : m_operator(m)
        , m_operand(std::move(e))
    {}

    template<class TT>
    ExprGenerator<TT> GetChildren(this TT& self)
    {
        co_yield *self.m_operand;
    }
    Expression* GetParent() const { return m_parent; }
    void SetParent(Expression* parent) { m_parent = parent; }

};
class RuntimeBinaryOperatorInvokation final
{
public:
    enum class Type{Addition,Subtraction,Multiplication};
private:
    Expression* m_parent = nullptr;
    Type m_type;
    xtd::indirect<Expression> m_operand1;
    xtd::indirect<Expression> m_operand2;

public:

    RuntimeBinaryOperatorInvokation(Type m, xtd::indirect<Expression> e1, xtd::indirect<Expression> e2)
        : m_type(m)
        , m_operand1(std::move(e1))
        , m_operand2(std::move(e2))
    {
    }

    template<class TT>
    ExprGenerator<TT> GetChildren(this TT& self)
    {
        co_yield *self.m_operand1;
        co_yield *self.m_operand2;
    }
    Expression* GetParent() const { return m_parent; }
    void SetParent(Expression* parent) { m_parent = parent; }


};
class UnconditionalConversionInvokation final
{
    Expression* m_parent = nullptr;
    xtd::indirect<Expression> m_left;
    xtd::indirect<Expression> m_right;

public:
    UnconditionalConversionInvokation(xtd::indirect<Expression> left,xtd::indirect<Expression> right)
        : m_left(std::move(left))
        , m_right(std::move(right))
    {
    }

    template<class TT> ExprGenerator<TT> GetChildren(this TT& self)
    {
        co_yield *self.m_left;
        co_yield *self.m_right;
    }
    template<class TT> auto& GetLeft(this TT& self)
    {
        return *self.m_left;
    }

    template<class TT> auto& GetRight(this TT& self)
    {
        return *self.m_right;
    }
    Expression* GetParent() const { return m_parent; }
    void SetParent(Expression* parent) { m_parent = parent; }

};
class AssignmentInvokation final
{
    Expression* m_parent = nullptr;

    xtd::indirect<Expression> m_left;
    xtd::indirect<Expression> m_right;

public:
    AssignmentInvokation(xtd::indirect<Expression> left,xtd::indirect<Expression> right)
        : m_left(std::move(left)),
          m_right(std::move(right))
    {
    }

    template<class TT>
    ExprGenerator<TT> GetChildren(this TT& self)
    {
        co_yield *self.m_left;
        co_yield *self.m_right;
    }

    template<class TT>
    auto& GetLeft(this TT& self)
    {
        return *self.m_left;
    }

    template<class TT>
    auto& GetRight(this TT& self)
    {
        return *self.m_right;
    }

    Expression* GetParent() const
    {
        return m_parent;
    }

    void SetParent(Expression* parent)
    {
        m_parent = parent;
    }
};

using TInvokationBase =
xtd::OneOf<RuntimeUnaryOperatorInvokation,RuntimeBinaryOperatorInvokation,ReturnInvokation,TemplateInvokation,NamedInvokation,NamespaceAccessInvokation,MemberLookupInvokation,UnconditionalConversionInvokation,AssignmentInvokation>;

class Invokation : public TInvokationBase
{
public:
    using TInvokationBase::OneOf;

    Expression* GetParent() const
    {
        return Invoke([](auto& value) { return value.GetParent(); });
    }

    void SetParent(Expression* parent)
    {
        Invoke([&](auto& value) { value.SetParent(parent); });
    }

    template<class TT>
    ExprGenerator<TT> GetChildren(this TT& self)
    {
        return self.Invoke([](auto& p) {return p.GetChildren(); });
    }
   
};

class RefName final : public std::wstring
{
public:
    using std::wstring::wstring;
    Expression* m_parent = nullptr;

    template<class TT>
    ExprGenerator<TT> GetChildren(this TT& self)
    {
        co_return;
    }
    Expression* GetParent() const { return m_parent; }
    void SetParent(Expression* parent) { m_parent = parent; }

};

class SideEffect final
{
    Expression* m_parent = nullptr;
    RefName m_variable;
    xtd::indirect<Expression> m_resultType;
public:
    SideEffect(RefName variable,xtd::indirect<Expression> resultType)
        : m_variable(std::move(variable))
        , m_resultType(std::move(resultType))
    {
        
    }

    template<class TT>
    ExprGenerator<TT> GetChildren(this TT& self)
    {
        co_yield *self.m_resultType;
    }
    Expression* GetParent() const { return m_parent; }
    void SetParent(Expression* parent) { m_parent = parent; }

};

class Declaration final
{
    Expression* m_parent = nullptr;
    xtd::indirect<Expression> m_typeExpression;
    std::wstring m_name;


public:
    Declaration(xtd::indirect<Expression> typeExpression,std::wstring name)
        : m_typeExpression(std::move(typeExpression))
        , m_name(std::move(name))
    {
    }
    Expression GetDeclaredType() const;
    const Expression& GetDefiningExpression() const;
    bool IsParameter() const;
    bool IsGenericParameter() const;
    bool IsTypeVariable() const;
    bool IsLabelVariable() const;
    bool IsConstexpr() const;
    bool IsRuntimeVariable() const;

    const std::wstring& GetName() const {return m_name;}

    template<class TT>
    ExprGenerator<TT> GetChildren(this TT& self)
    {
        co_yield *self.m_typeExpression;
    }
    Expression* GetParent() const { return m_parent; }
    void SetParent(Expression* parent) { m_parent = parent; }

};

class BlockExpression final
{
    Expression* m_parent = nullptr;
    std::vector<Expression> m_content;
public:   
    BlockExpression(std::vector<Expression> m)
        : m_content(std::move(m))
    {
    }

    template<class TT>
    auto& GetContent(this TT& self)
    {
        return m_content;
    }

    template<class TT>
    ExprGenerator<TT> GetChildren(this TT& self)
    {
        co_yield std::ranges::elements_of(self.m_content);
    }
    Expression* GetParent() const { return m_parent; }
    void SetParent(Expression* parent) { m_parent = parent; }
    template<class TT> auto& GetContent(this TT& self)
    {
        return self.m_content;
    }

};

class BrachingExpression final
{
private:
    Expression* m_parent = nullptr;
    xtd::indirect<Expression> m_condition;
    xtd::indirect<Expression> m_trueCase;
    xtd::indirect<Expression> m_falseCase;


public: 
    BrachingExpression(xtd::indirect<Expression> condition,xtd::indirect<Expression> trueCase,xtd::indirect<Expression> falseCase)
        : m_condition(std::move(condition))
        , m_trueCase(std::move(trueCase))
        , m_falseCase(std::move(falseCase))
    {
    }

    template<class TT>
    ExprGenerator<TT> GetChildren(this TT& self)
    {
        co_yield *self.m_condition;
        co_yield *self.m_trueCase;
        co_yield *self.m_falseCase;
    }
    Expression* GetParent() const { return m_parent; }
    void SetParent(Expression* parent) { m_parent = parent; }



};

class Eval final
{
    Expression* m_parent = nullptr;
    xtd::indirect<Expression> m_expression;
public:
    Eval(xtd::indirect<Expression> expr)
        : m_expression(std::move(expr))
    {

    }

    template<class TT>
    ExprGenerator<TT> GetChildren(this TT& self)
    {
        co_yield *self.m_expression;
    }
    Expression* GetParent() const { return m_parent; }
    void SetParent(Expression* parent) { m_parent = parent; }


};

using TExpressionBaseType =
xtd::OneOf<Declaration, Invokation,ValueExpression, SideEffect, RefName, BlockExpression,BrachingExpression, Eval>;

class Expression : public TExpressionBaseType
{
public:
    using TDeclaration = Declaration;
    using TInvokation = Invokation;
    using TValueExpression = ValueExpression;
    using TSideEffect = SideEffect;
    using TRefName = RefName;
    using TBlockExpression = BlockExpression;
    using TBrachingExpression = BrachingExpression;
    using TEval = Eval;

    using TExpressionBaseType::OneOf;
    using DeclarationRef = std::optional<std::reference_wrapper<const Expression>>;
    using ExecutionPath = std::vector<const Expression*>;
    using ExecutionPaths = std::vector<ExecutionPath>;

    Expression* GetParent() const
    {
        return Invoke([](const auto& node) { return node.GetParent();});    
    }

    void SetParent(Expression* parent)
    {
         Invoke([&](auto& node){node.SetParent(parent);});
    }

    template<class TT>
    ExprGenerator<TT> GetChildren(this TT& self)
    {
        return self.Invoke([](auto&& p) {return p.GetChildren(); });
    }
    
    void LinkParents(Expression* parent = nullptr)
    {
        SetParent(parent);
        for (auto& ch : GetChildren())
        {
            ch.LinkParents(this);
        }
    }
    
    std::generator<const Expression&> GetPathToRoot() const
    {
        for (auto* p = this; p; p = p->GetParent())
        {
            co_yield *p;
        }
    }

    bool IsLambdaBoundary() const
    {
        return As<ValueExpression, lambda_value>() != nullptr;
    }
    
    bool IsScopeBoundary() const
    {
        return As<BlockExpression>() || As<ValueExpression, tuple>() || IsLambdaBoundary();
    }

    std::generator<const Expression&> GetIntroducedDeclarations() const;
    std::optional<DeclarationRef> FindConstexprVariable(std::wstring_view name) const;
    DeclarationRef FindRuntimeVariable(std::string_view name) const;
    
    // Separate from lexical lookup: a value cannot capture external runtime storage implicitly. Its own lambda parameters/locals are still legal.
    
    void ValidateValueDependencies() const;
    void ValidateReturnPlacement() const;
    ExecutionPaths EnumeratePaths(ExecutionPaths paths = { {} }) const;
    static bool HasReturned(const ExecutionPath& path)
    {
        return !path.empty() && path.back()->As<Invokation, ReturnInvokation>();
    }
    static ExecutionPaths TruncateAt(const ExecutionPaths& paths, const Expression& sentinel)
    {
        ExecutionPaths result;
        for (const auto& path : paths)
        {
            auto end = std::ranges::find(path, &sentinel);
            if (end != path.end())
            {
                result.emplace_back(path.begin(), end);
            }
        }
        return result;
    }
    std::vector<const Expression*> GetReturnExitedBlocks() const;
    // Structural comparison of already reduced type values only.
    bool IsEquivalentTo(const Expression& other) const;    
};


template<class TSpecific>
class ExpView
{
    using Owner = std::conditional_t<std::is_const_v<TSpecific>, const Expression, Expression>;
    using Alternative = std::remove_const_t<TSpecific>;
    Owner* m_expr;
    explicit ExpView(Owner& expr) : m_expr(&expr) {}

public:
    static std::optional<ExpView> FromExpr(Owner& expr)
    {
        if (expr.template As<Alternative>()) return ExpView(expr);
            return std::nullopt;
    }
    
    static std::optional<ExpView> FromExpr(Owner&&) = delete;
    static std::optional<ExpView> FromExpr(const Expression&&) requires (!std::is_const_v<TSpecific>) = delete;
    
    TSpecific& GetExpression()
    {
        return *m_expr->template As<Alternative>();
    }

    const Alternative& GetExpression() const { return *std::as_const(*m_expr).template As<Alternative>(); }};
   
inline const Expression* tuple::GetEntryDeclaration(const Expression& entry)
{
    if (entry.As<Declaration>())
        return &entry;
        
    const auto* call = entry.As<Invokation, NamedInvokation>();
        /*
    if (!call || call->m_args.size() != 2)
        return nullptr;
        
    const auto* name = call->callable->As<RefName>();

    if (name && *name == "=" && call->m_args.front().As<Declaration>())
        return &call->m_args.front();
                */
    return nullptr;
}

inline std::optional<std::string> tuple::GetEntryName(std::size_t index) const
{/*
    if (const auto* d = GetEntryDeclaration(m_entries.at(index)))
        return d->As<Declaration>()->m_name;
            */
    return std::nullopt;
}
    
inline const Expression* tuple::FindNamedEntry(std::string_view name) const
{
    const Expression* result = nullptr;
    /*
    for (const auto& entry : m_entries)
    {
        if (const auto* d = GetEntryDeclaration(entry); d && d->As<Declaration>()->m_name == name)
        {
            if (result)
                throw std::logic_error("Ambiguous tuple element name");
                    
                result = &entry;
        }
    }
    */
    return result;
}
    
inline bool tuple::IsNamedTuple() const
{
    return std::ranges::any_of(m_entries, [](const Expression& e) { return GetEntryDeclaration(e); });
}
    
inline std::vector<std::size_t> tuple::MatchNamedLayout(const tuple& layout) const
{
    if (!IsTypeTuple() || !layout.IsTypeTuple())
        throw std::logic_error("Named layout matching requires reduced tuple types");
            
    if (m_entries.size() != layout.m_entries.size())
        throw std::logic_error("Named layout element count mismatch");
        /*
    // Validate both sides, including names absent from the other layout.
        
        for (const auto* t : { this, &layout })
        {
            for (const auto& entry : t->m_entries)
            {
                const auto* d = entry.As<Declaration>();
                if (!d)
                    throw std::logic_error("Named layout requires named entries");

                (void)t->FindNamedEntry(d->m_name); // Detect duplicate names.
            }
        }
        */
        std::vector<std::size_t> result;
      /*
        for (const auto& entry : layout.m_entries)
        {
            const auto& d = *entry.As<Declaration>();
            const auto* actual = FindNamedEntry(d.m_name);
            
            if (!actual)
                throw std::logic_error("Missing named layout element: " + d.m_name);
            
            if (!actual->As<Declaration>()->m_typeExpression->IsEquivalentTo(*d.m_typeExpression))
                throw std::logic_error("Named layout element type mismatch: " + d.m_name);
            result.push_back(static_cast<std::size_t>(actual - m_entries.data()));
        }
    */
        return result;
    }
    
inline bool tuple::IsTypeTuple() const
{
    if (m_entries.empty())
        return false;

    return std::ranges::all_of(m_entries,
        [](const Expression& entry)
        {
            const auto* value =entry.As<ValueExpression>();
            return value && value->IsTypeValue();
        });
}

inline bool tuple::IsValueTuple() const
{
    // Not every non-type tuple is known to be a value (e.g. unresolved types).
    if (m_entries.empty())
        return false;
            
    return std::ranges::any_of(m_entries, [](const Expression& e)
    {
        if (e.As<Invokation, NamedInvokation>() && GetEntryDeclaration(e))
            return true;

        const auto* v = e.As<ValueExpression>();
        return v && v->Is<lambda_value>();
    });
}

inline bool ValueExpression::IsTypeValue() const
{
    if (Is<xtd::TypeCollection<bit_type, empty_type, unit_type, type_type, label_type>>())
        return true;

    if (const auto* r = As<eref_type>())
        return r->m_type && r->m_type->As<ValueExpression>() && r->m_type->As<ValueExpression>()->IsTypeValue();

    if (const auto* r = As<borrowed_type>())
        return r->m_type && r->m_type->As<ValueExpression>() && r->m_type->As<ValueExpression>()->IsTypeValue();

    if (const auto* t = As<tuple>())
        return t->IsTypeTuple();
        
    if (const auto* u = As<one_of>())
        return !u->m_entries.empty() && std::ranges::all_of(u->m_entries, [](const Expression& e) {const auto* v = e.As<ValueExpression>(); return v && v->IsTypeValue();});
       
    return false;
}
    
inline bool ValueExpression::IsConstEvalType() const
{
    // Provisional interpretation: the metatype requires compile-time values.
    // A structural type containing it is also compile-time-only here.

    if (Is<type_type>())
        return true;

    /*
    if (const auto* t = As<tuple>(); t && t->IsTypeTuple())
        return std::ranges::any_of(t->m_entries, [](const Expression& e) {const auto* d = e.As<Declaration>();
    return (d ? *d->m_typeExpression : e).As<ValueExpression>()->IsConstEvalType();});
    */
    // Disjunction rules are not decided; do not infer them from layout.
    return false;
}

inline bool ValueExpression::IsConstExprReduced() const
{

    if (Is<xtd::TypeCollection<bit_value,bit_type, empty_type, unit_type, type_type, label_type>>())
        return true;

    if (Is<xtd::TypeCollection<eref_type, borrowed_type>>())
        return IsTypeValue();

    return true;
/*
    auto reduced = [](const Expression& e) {const auto* d = e.As<Declaration>();const auto* v = (d ? *d->m_typeExpression : e).As<ValueExpression>();return v && v->IsConstExprReduced();};

    if (const auto* t = As<tuple>())
        return !t->m_entries.empty() && std::ranges::all_of(t->m_entries, reduced);

            
    if (const auto* u = As<one_of>())
        return IsTypeValue() && std::ranges::all_of(u->m_entries, reduced);
*/        
    return false;
}

inline Expression Declaration::GetDeclaredType() const
{
    return *m_typeExpression;
}
inline const Expression& Declaration::GetDefiningExpression() const
{
    return *this;
    /*
    const auto* call = m_parent ? m_parent->As<Invokation, NamedInvokation>() : (const NamedInvokation*) nullptr;

    if (!call || call->m_args.size() != 2 || call->m_args[0].As<Declaration>() != this)
        throw std::logic_error("Expected defining assignment");

    const auto* name = call->callable->As<RefName>();

    if (!name || *name != "=")
        throw std::logic_error("Expected defining assignment operator");
            
    return call->m_args[1];
    */
}
inline bool Declaration::IsParameter() const
{
    const auto* l = m_parent ? m_parent->As<ValueExpression, lambda_value>() : nullptr;
    return l && std::ranges::any_of(l->m_parameters, [&](const Expression& e) { return e.As<Declaration>() == this; });
}
inline bool Declaration::IsGenericParameter() const
{
    const auto* l = m_parent ? m_parent->As<ValueExpression, lambda_value>() : nullptr;
    return l && std::ranges::any_of(l->m_genericParameters, [&](const Expression& e) { return e.As<Declaration>() == this; });
}
inline bool Declaration::IsTypeVariable() const
{
    const auto* v = m_typeExpression->As<ValueExpression>();

    if (!v || !v->IsTypeValue())
        throw std::logic_error("Declared type requires reduction");

    return v->Is<type_type>();
}
inline bool Declaration::IsLabelVariable() const
{
    return m_typeExpression->As<ValueExpression, label_type>() != nullptr;
}
inline bool Declaration::IsConstexpr() const
{
    if (IsLabelVariable())
        return false; // Preserve symbolic label distinction.        

    return /*m_isConstexpr ||*/ IsGenericParameter() || IsTypeVariable();
}
inline bool Declaration::IsRuntimeVariable() const
{
    return !IsLabelVariable() && !IsConstexpr();
}
inline std::generator<const Expression&> Expression::GetIntroducedDeclarations() const
{
    
    if (IsScopeBoundary() || As<BrachingExpression>() || As<Eval>() || As<Invokation, TemplateInvokation>() || As<ValueExpression>())
        co_return;

    // Member/namespace selectors are not lexical declaration sites.
    if (As<Invokation, MemberLookupInvokation>() || As<Invokation, NamespaceAccessInvokation>()) 
        co_return;
           
    for (const auto& child : GetChildren())
    {
        for (const auto& d : child.GetIntroducedDeclarations())
        {
            co_yield d;
        }
    }

    if (As<Declaration>())
        co_yield *this;
}
inline std::optional<Expression::DeclarationRef> Expression::FindConstexprVariable(std::wstring_view name) const
{
    auto consider = [&](const Expression& entry) -> std::optional<DeclarationRef>
        {
                for (const auto& d : entry.GetIntroducedDeclarations())
                    {
                        const auto* decl = d.As<Declaration>();
                        /*
                        if (decl->m_name != name || !decl->IsConstexpr())
                            continue;
                        */
                        return std::cref(d);                        
                    }                    
                    return std::nullopt;
        };

    for (const auto scope : GetPathToRoot())
    {
            if (const auto* l = scope.As<ValueExpression, lambda_value>())
            {
                for (const auto& p : l->m_genericParameters)
                {
                    if (const auto c = consider(p))
                        return c;
                }
                for (const auto& p : l->m_parameters)
                {
                    if (const auto c = consider(p))
                        return c;
                }
            }
            else if (const auto* b = scope.As<BlockExpression>())
            {
                for (const auto& e : b->GetContent())
                {
                    if (const auto c = consider(e))
                        return c;
                }
            }
            else if (const auto* t = scope.As<ValueExpression, tuple>())
            {
                for (const auto& e : t->m_entries)
                {
                    if (const auto c = consider(e))
                        return c;
                }
            }

    }       
    return std::nullopt;
}
inline Expression::DeclarationRef Expression::FindRuntimeVariable(std::string_view name) const
{
    const Expression* child = this;

    for (const auto scope : GetPathToRoot())
    {
        if (const auto* l = scope.As<ValueExpression, lambda_value>())
        {
            if (std::ranges::any_of(l->m_genericParameters, [&](const Expression& p) { return &p == child; }))
                continue;

            for (const auto& p : l->m_parameters)
            {
                if (&p == child) break;
                /*
                if (const auto* d = p.As<Declaration>(); d && d->m_name == name && d->IsRuntimeVariable())
                    return std::cref(p);
                */
            }
            
            continue;

        }

            if (scope.Is<xtd::TypeCollection<BrachingExpression, Eval>>() or scope.As<Invokation, TemplateInvokation>() or scope.As<Invokation, NamespaceAccessInvokation>() or scope.As<Invokation, MemberLookupInvokation>())
               continue;


            for (const auto& entry : scope.GetChildren())
            {
                if (&entry == child)
                    break;

                for (const auto& d : entry.GetIntroducedDeclarations())
                {
                    /*
                    if (const auto* decl = d.As<Declaration>(); decl->m_name == name && decl->IsRuntimeVariable())
                        return std::cref(d);
                    */
                }
            }
        }
        
        return std::nullopt;
}
inline Expression::ExecutionPaths Expression::EnumeratePaths(ExecutionPaths paths) const
{
    if (std::ranges::all_of(paths, &HasReturned))
        return paths;

    // Source paths only. Neither compile-time reduction nor implicit lifecycle operations are executed here.    
    if (const auto* b = As<BrachingExpression>())
    {
        
        ExecutionPaths result;
        /*
        paths = b->GetCondition().EnumeratePaths(std::move(paths));
        
        ExecutionPaths live;
        
        for (auto& path : paths)
        {
            (HasReturned(path) ? result : live).push_back(std::move(path));
        }
        
        if (not live.empty())        
        {
            auto t = b->GetTrueCase().EnumeratePaths(live);
            auto f = b->GetFalseCase().EnumeratePaths(std::move(live));
            
            for (auto& p : t)
            {
                result.push_back(std::move(p));
            }
            
            for (auto& p : f)
            {
                result.push_back(std::move(p));
            }
            
        }
        */
        paths = std::move(result);       
    }    
    else if (Is<BlockExpression>() or Is<Invokation, xtd::TypeCollection<NamedInvokation,ReturnInvokation>>())
    {    
        for (const auto& child : GetChildren())
        {
            paths = child.EnumeratePaths(std::move(paths));
        }        
    }
    else if (const auto* t = As<ValueExpression, tuple>(); t && !t->IsTypeTuple())
    {
        for (const auto& entry : t->m_entries)
        {
            paths = entry.EnumeratePaths(std::move(paths));
        }     
    }
    else if (const auto* m = As<Invokation, MemberLookupInvokation>())
    {
        /*
        paths = m->left->EnumeratePaths(std::move(paths));
        */
    }
    
    // Eval, template application, namespace access, type syntax and lambda    
    // literals are atomic until the reduction model is specified.
    for (auto& path : paths)
    {
        if (!HasReturned(path))
        {
            path.push_back(this);
        }
    }
    return paths;
}
inline std::vector<const Expression*> Expression::GetReturnExitedBlocks() const
{
    if (not Is<Invokation, ReturnInvokation>())
        throw std::logic_error("Expected return");
    
    ValidateReturnPlacement();
    
    std::vector<const Expression*> result;
    
    for (const auto p : GetPathToRoot())
    {
        if (p.IsLambdaBoundary())
            break;

        if (p.Is<BlockExpression>())
        {
            result.push_back(&p);
        }
    }

    return result;
    
}
inline bool Expression::IsEquivalentTo(const Expression& other) const
{
    const auto* a = As<ValueExpression>();
    const auto* b = other.As<ValueExpression>();

    if (not a or not b or not a->IsTypeValue() or not b->IsTypeValue())
        throw std::logic_error("Equivalence requires reduced type values");

    if (a->index() != b->index())
        return false;

    if (const auto* r = a->As<eref_type>())
        return r->m_type->IsEquivalentTo(*b->As<eref_type>()->m_type);

    if (const auto* r = a->As<borrowed_type>())
        return r->m_type->IsEquivalentTo(*b->As<borrowed_type>()->m_type);

    if (const auto* t = a->As<tuple>())
    {
        const auto& r = b->As<tuple>()->m_entries;

        if (t->m_entries.size() != r.size())
            return false;

        for (const auto i : std::views::iota(0u,r.size()))
        {
            const auto& l = t->m_entries[i];
            const auto* ld = l.As<Declaration>();
            const auto* rd = r[i].As<Declaration>();
            /*
            if (bool(ld) != bool(rd) or (ld && ld->m_name != rd->m_name))
                return false;
            
            if (!(ld ? *ld->m_typeExpression : l).IsEquivalentTo(rd ? *rd->m_typeExpression : r[i]))
                return false;
            */
        }

        
        return true;
        
    }
    
    if (const auto* u = a->As<one_of>())
    {
        // Anonymous unions compare as sets of flattened alternatives.
        // Singleton union vs non-union remains distinct until normalization.
        auto flatten = [](auto&& self, const one_of& source,std::vector<const Expression*>& out) -> void
        {
            for (const auto& e : source.m_entries)
            {
                if (const auto* nested = e.As<ValueExpression, one_of>())
                    self(self, *nested, out);
                else out.push_back(&e);
            }
        };

        std::vector<const Expression*> lhs;
        std::vector<const Expression*> rhs;
        
        flatten(flatten, *u, lhs);
        flatten(flatten, *b->As<one_of>(), rhs);
        
        auto contained = [](const auto& l, const auto& r)
        {
            return std::ranges::all_of(l, [&](const Expression* e)
            {
                return std::ranges::any_of(r, [&](const Expression* f)
                {
                    return e->IsEquivalentTo(*f);
                });                    
            });                    
        };
            
        return contained(lhs, rhs) && contained(rhs, lhs);
        
    }
    
    return true;

}









class Converions
{
    static nsExpression::Expression FromSemantics(const nsContextFree::ISemantics& s)
    {
        return s.Invoke([](const auto& p) {return Converions::FromSemantics(p); });
    }

    static nsExpression::Expression FromSemantics(const nsContextFree::ISemantics::TControlFlow& s)
    {
        return nsExpression::BrachingExpression
        (
            xtd::indirect<nsExpression::Expression>::FromValue(Converions::FromSemantics(s.GetCondition())),
            xtd::indirect<nsExpression::Expression>::FromValue(Converions::FromSemantics(s.GetTrueCase())),
            xtd::indirect<nsExpression::Expression>::FromValue(Converions::FromSemantics(s.GetTrueCase()))
        );
    }

    static nsExpression::Expression FromSemantics(const nsContextFree::ISemantics::TRef& s)
    {
        if (auto p = s.As<Identifier>())
        {
            return nsExpression::Expression::TRefName(*p);
        }
        else if (auto p = s.As<HOperator>())
        {
            if (p->Is<ValueOperator, InfixPlusOperator>())
            {
                return nsExpression::Expression::TRefName(L"+");
            }
            else if (p->Is<ValueOperator, InfixMinusOperator>())
            {
                return nsExpression::Expression::TRefName(L"-");
            }
            else if (p->Is<ValueOperator, InfixMultOperator>())
            {
                return nsExpression::Expression::TRefName(L"*");
            }
            else if (p->Is<ValueOperator, InfixDivOperator>())
            {
                return nsExpression::Expression::TRefName(L"/");
            }
            else if (p->Is<ValueOperator, InfixAssignOperator>())
            {
                return nsExpression::Expression::TRefName(L"=");
            }
            else if (p->Is<ValueOperator, InfixDotOperator>())
            {
                return nsExpression::Expression::TRefName(L".");
            }
            else if (p->Is<ValueOperator, InfixAsOperator>())
            {
                return nsExpression::Expression::TRefName(L"as");
            }
            else if (p->Is<ValueOperator, InfixWithOperator>())
            {
                return nsExpression::Expression::TRefName(L"with");
            }
            else if (p->Is<TypeOperator, ConstPrefixOperator>())
            {
                return nsExpression::Expression::TRefName(L"const");
            }
            else if (p->Is<TypeOperator, MaybePrefixOperator>())
            {
                return nsExpression::Expression::TRefName(L"maybe");
            }
            else if (p->Is<TypeOperator, OrTypeInfixOperator>())
            {
                return nsExpression::Expression::TRefName(L"or");
            }
            else if (p->Is<TypeOperator, AndTypeInfixOperator>())
            {
                return nsExpression::Expression::TRefName(L"and");
            }
            else if (p->Is<TypeOperator, AccessTypeInfixOperator>())
            {
                return nsExpression::Expression::TRefName(L"::");
            }

            throw std::logic_error("unknown operator");
        }
        throw std::logic_error("");
    }

    static nsExpression::Expression FromSemantics(const nsContextFree::ISemantics::TInvoke& s)
    {
        using namespace nsExpression;
        using BinaryType = RuntimeBinaryOperatorInvokation::Type;
        using UnaryType = RuntimeUnaryOperatorInvokation::Type;

        auto w = FromSemantics(s.GetInvokable());

        auto args = s.GetArguments() | std::views::transform([](const auto& arg){return FromSemantics(arg);}) | std::ranges::to<std::vector>();


        if (const auto* ref = w.As<nsExpression::Expression::TRefName>())
        {
            if (*ref == L"::")
            {
                if (args.size() != 2)
                    throw std::logic_error("Expected two operands");

                return nsExpression::Expression::TInvokation(NamespaceAccessInvokation
                    (
                        xtd::indirect<nsExpression::Expression>::FromValue(std::move(args[0])),
                        xtd::indirect<nsExpression::Expression>::FromValue(std::move(args[1]))
                    ));
            }
            else if (*ref == L".")
            {
                if (args.size() != 2)
                    throw std::logic_error("Expected two operands");

                return nsExpression::Expression::TInvokation(MemberLookupInvokation
                    (
                        xtd::indirect<nsExpression::Expression>::FromValue(std::move(args[0])),
                        xtd::indirect<nsExpression::Expression>::FromValue(std::move(args[1]))
                    ));
            }
            else if (*ref == L"as")
            {
                if (args.size() != 2)
                    throw std::logic_error("Expected two operands");

                return nsExpression::Expression::TInvokation(UnconditionalConversionInvokation
                    (
                        xtd::indirect<nsExpression::Expression>::FromValue(std::move(args[0])),
                        xtd::indirect<nsExpression::Expression>::FromValue(std::move(args[1]))
                    ));
            }
            else if (*ref == L"+")
            {
                if (args.size() != 2)
                    throw std::logic_error("Expected two operands");

                return nsExpression::Expression::TInvokation(RuntimeBinaryOperatorInvokation
                (
                    BinaryType::Addition,
                    xtd::indirect<nsExpression::Expression>::FromValue(std::move(args[0])),
                    xtd::indirect<nsExpression::Expression>::FromValue(std::move(args[1]))
                ));
            }
            else if (*ref == L"-")
            {
                if (args.size() == 1)
                {
                    return nsExpression::Expression::TInvokation(RuntimeUnaryOperatorInvokation
                    (
                        UnaryType::Negation,
                        xtd::indirect<nsExpression::Expression>::FromValue(std::move(args[0]))
                    ));
                }

                if (args.size() != 2)
                    throw std::logic_error("Expected one or two operands");

                return nsExpression::Expression::TInvokation(RuntimeBinaryOperatorInvokation
                (
                    BinaryType::Subtraction,
                    xtd::indirect<nsExpression::Expression>::FromValue(std::move(args[0])),
                    xtd::indirect<nsExpression::Expression>::FromValue(std::move(args[1]))
                ));
            }
            else if (*ref == L"*")
            {
                if (args.size() != 2)
                    throw std::logic_error("Expected two operands");

                return nsExpression::Expression::TInvokation(RuntimeBinaryOperatorInvokation
                (
                    BinaryType::Multiplication,
                    xtd::indirect<nsExpression::Expression>::FromValue(std::move(args[0])),
                    xtd::indirect<nsExpression::Expression>::FromValue(std::move(args[1]))
                ));
            }
            else if (*ref == L"/")
            {
                throw std::logic_error("Division not supporeted");
            }
            else if (*ref == L"=")
            {
                if (args.size() != 2)
                    throw std::logic_error("Expected two operands");

                return Expression::TInvokation
                (
                    AssignmentInvokation(xtd::indirect<Expression>::FromValue(std::move(args[0])),
                                         xtd::indirect<Expression>::FromValue(std::move(args[1])))
                );

            }
            else if (*ref == L"with")
            {
                throw std::logic_error("With invocation not implemented");
            }
            else if (*ref == L"const")
            {
                throw std::logic_error("Const invocation not implemented");
            }
            else if (*ref == L"maybe")
            {
                throw std::logic_error("Maybe invocation not implemented");
            }
            else if (*ref == L"or")
            {
                throw std::logic_error("Type disjunction not implemented");
            }
            else if (*ref == L"and")
            {
                throw std::logic_error("Type conjunction not implemented");
            }
        }

        return nsExpression::Expression::TInvokation(NamedInvokation
        (
            xtd::indirect<nsExpression::Expression>::FromValue(std::move(w)),
            std::move(args)
        ));

    }

    static nsExpression::Expression FromSemantics(const nsContextFree::ISemantics::TLambda& s)
    {
        using Ptr = xtd::indirect<nsExpression::Expression>;

        auto args = s.GetArgs() | std::views::transform([](const auto& arg) {return FromSemantics(arg);}) | std::ranges::to<std::vector>();
        auto body = s.GetBody() | std::views::transform([](const auto& expr) {return FromSemantics(expr);}) | std::ranges::to<std::vector>();

        return nsExpression::ValueExpression(nsExpression::lambda_value{.m_parameters = std::move(args),
                                                                        .m_returnType = Ptr::FromValue(nsExpression::RefName(L"auto")),
                                                                        .m_body = Ptr::FromValue(nsExpression::BlockExpression(std::move(body)))});
    }

    static nsExpression::Expression FromSemantics(const nsContextFree::ISemantics::TNumeric& s)
    {        
        return nsExpression::ValueExpression(nsExpression::UntypedNumeric(nullptr,s.m_literal.m_digits));
    }

    static nsExpression::Expression FromSemantics(const nsContextFree::ISemantics::TDeclar& s)
    {
        const auto* name = s.m_name.As<Identifier>();

        if (!name)
            throw std::logic_error("Expected declaration name");

        return nsExpression::Declaration(xtd::indirect<nsExpression::Expression>::FromValue(FromSemantics(*s.m_type)),std::wstring(name->begin(), name->end()));
    }

};



class CallFrame
{
    std::unordered_map<std::wstring, Expression> m_variables;

public:
    bool Emplace(std::wstring name, Expression value)
    {
        return m_variables.emplace(std::move(name), std::move(value)).second;
    }
    std::optional<Expression*> Get(std::wstring_view name)
    {
        auto& variables = m_variables;

        if (auto it = variables.find(std::wstring(name)); it != variables.end())
            return &it->second;

        return std::nullopt;
    }


    
};

class ExecutionContext
{
    std::vector<CallFrame> m_stack;

public:
    std::optional<Expression*> Find(std::wstring_view name)
    {
        if (m_stack.empty())
            return std::nullopt;

        return m_stack.back().Get(name);
    }

    void Add(CallFrame f)
    {
        m_stack.push_back(std::move(f));
    }

    bool Add(std::wstring name, Expression value)
    {
        if (m_stack.empty())
            throw std::logic_error("No active call frame");

        return m_stack.back().Emplace(std::move(name), std::move(value));
    }

    void Ret()
    {
        m_stack.pop_back();
    }


};

class ExpressionReducer
{
public:

    static Expression Reduce(const Expression& expression, ExecutionContext& context)
    {
        if (const auto* ref = expression.As<RefName>())
            return ReduceReference(*ref, context);

        if (const auto* ref = expression.As<SideEffect>())
            return ReduceReference(*ref, context);

        if (const auto* ref = expression.As<BlockExpression>())
        {
        }

        if (const auto* ref = expression.As<BrachingExpression>())
        {
        }

        if (const auto* ref = expression.As<Eval>())
        {
        }
      
        if (const auto* ref = expression.As<ValueExpression>())
        {
            return ReduceTuple(*product, context);
        }

        
        return expression;
    }

    static Expression ReduceInvokation(const Invokation& invokation, ExecutionContext& context)
    {
        if (const auto a = invokation.As<RuntimeUnaryOperatorInvokation>())
        {
        }

        if (const auto b = invokation.As<RuntimeBinaryOperatorInvokation>())
        {
        }
        
        if (const auto c = invokation.As<ReturnInvokation>())
        {
        }
        
        if (const auto d = invokation.As<TemplateInvokation>())
        {
        }
        
        if (const auto d = invokation.As<NamedInvokation>())
        {
            return ReduceNamedInvocation(*d, context);
        }

        if (const auto d = invokation.As<NamespaceAccessInvokation>())
        {

        }
        
        if (const auto d = invokation.As<MemberLookupInvokation>())
        {
            return ReduceMemberLookup(*d, context);
        }

        if (const auto d = invokation.As<UnconditionalConversionInvokation>())
        {
            return ReduceUnconditionalConversion(*d, context);
        }

        if (const auto d = invokation.As<AssignmentInvokation>())
        {
            return ReduceAssignment(*d, context);
        }

        throw std::logic_error("not impl");
        
    }

    static Expression ReduceMemberLookup(const MemberLookupInvokation& call, ExecutionContext& context)
    {
        const auto left = Reduce(call.GetLeft(), context);
        const auto* member = call.GetRight().As<RefName>();

        if (const auto valueExpression = left.As<ValueExpression>())
        {
            //direct lookup;
            if (const auto constexprvalue = left.FindConstexprVariable(*member))
                return **constexprvalue;

            throw std::logic_error("member not found");
        }
        else if (const auto ref = left.As<RefName>())
        {
            if (const auto runtimeValue = context.Find(*member))
                return **runtimeValue;

            if(const auto constexprvalue = left.FindConstexprVariable(*member))
                return **constexprvalue;

            throw std::logic_error("member not found");
        }
        else //temporary value
        {
            throw std::logic_error("not yet implemented");
        }

    }
  
    static Expression ReduceReference(const RefName& ref, ExecutionContext& context)
    {
        if (const auto optVariable = context.Find(ref))
            return **optVariable;

        Expression(ref).FindConstexprVariable(ref);

        return ref;
    }

    static Expression ReduceLambdaInvocation(const lambda_value& lambda,const std::vector<Expression>& args,ExecutionContext& context)
    {
        if (args.size() != lambda.m_parameters.size())
            throw std::logic_error("Argument count mismatch");

        if (!lambda.m_genericParameters.empty() || !lambda.m_effects.empty())
            throw std::logic_error("Unsupported lambda");

        CallFrame frame;

        for (const auto i : std::views::iota(0u, args.size()))
        {
            const auto* parameter = lambda.m_parameters[i].As<Declaration>();

            if (not parameter)
                throw std::logic_error("Expected parameter declaration");

            if (not frame.Emplace(parameter->GetName(), args[i]))
                throw std::logic_error("Duplicate parameter");
        }

        context.Add(std::move(frame));

        try
        {

            for (std::size_t i = 0; i < args.size(); ++i)
            {
                const auto* parameter = lambda.m_parameters[i].As<Declaration>();
                const auto type = Reduce(parameter->GetDeclaredType(), context);

                if (not MatchesType(args[i], type))
                    throw std::logic_error("Parameter type mismatch");
            }

            auto result = ReduceLambdaBody(*lambda.m_body, context);

            const auto returnType = Reduce(*lambda.m_returnType, context);

            if (!MatchesType(result, returnType))
                throw std::logic_error("Return type mismatch");

            context.Ret();

            return result;
        }
        catch (...)
        {
            context.Ret();
            throw;
        }
    }
    
    static Expression ReduceNamedInvocation(const NamedInvokation& call,ExecutionContext& context)
    {
        const auto callable = Reduce(call.GetCallable(), context);

        auto args = call.GetArguments() | std::views::transform([&](const auto& arg) {return Reduce(arg, context);}) | std::ranges::to<std::vector>();

        if (const auto* intrinsic = callable.As<ValueExpression, IntrinsicFunction>())
            return ReduceIntrinsic(*intrinsic, args, context);

        if (const auto* lambda = callable.As<ValueExpression, lambda_value>())
            return ReduceLambdaInvocation(*lambda, args, context);

        throw std::logic_error("Unsupported callable");
    }
    static Expression ReduceIntrinsic(const IntrinsicFunction& function,const std::vector<Expression>& args, ExecutionContext& context)
    {
        switch (function.GetType())
        {
        case IntrinsicFunction::Type::Nand:
            return ReduceNand(args, context);
        }

        throw std::logic_error("Unknown intrinsic");
    }
    static Expression ReduceAssignment(const AssignmentInvokation& call, ExecutionContext& context)
    {
        const auto* declaration = call.GetLeft().As<Declaration>();

        if (!declaration)
            throw std::logic_error("Expected initializing assignment");

        auto type = Reduce(declaration->GetDeclaredType(), context);

        auto value = Reduce(call.GetRight(), context);

        if (!MatchesType(value, type))
            throw std::logic_error("Initialization type mismatch");

        if (!context.Add(declaration->GetName(), std::move(value)))
            throw std::logic_error("Duplicate declaration");

        return ValueExpression(unit_type{});
    }

    static Expression ReduceLambdaBody(const Expression& body, ExecutionContext& context)
    {
        const auto* block = body.As<BlockExpression>();

        if (!block)
            throw std::logic_error("Expected function body");

        const auto& content = block->GetContent();

        if (content.size() != 1)
            throw std::logic_error("Unsupported function body");

        if (const auto* ret = content.front().As<Invokation, ReturnInvokation>())
            return Reduce(ret->GetReturnExpression(), context);

        throw std::logic_error("Expected return invocation");
    }

    static Expression ReduceNand(const std::vector<Expression>& args, ExecutionContext& context)
    {
        if (args.size() != 2)
            throw std::logic_error("NAND expects two arguments");

        const auto* a = args[0].As<ValueExpression, bit_value>();
        const auto* b = args[1].As<ValueExpression, bit_value>();

        if (!a || !b)
            throw std::logic_error("NAND expects bit values");

        return ValueExpression(bit_value{.m_value = !(a->m_value && b->m_value)});
    }
    static Expression ReduceUnconditionalConversion(const UnconditionalConversionInvokation& call, ExecutionContext& context)
    {
        const auto source = Reduce(call.GetLeft(), context);
        const auto target = Reduce(call.GetRight(), context);

        if (const auto* number = source.As<ValueExpression, UntypedNumeric>())
        {
            if (target.Is<ValueExpression, bit_type>())
                return NumericToBit(*number, context);
        }

        throw std::logic_error("Unsupported conversion");
    }
    static Expression NumericToBit(const UntypedNumeric& number, ExecutionContext& context)
    {
        bool value = false;

        if (number.m_value.empty())
            throw std::logic_error("Empty numeric literal");

        for (const auto digit : number.m_value)
        {
            if (value or (digit != L'0' and digit != L'1'))
            {
                throw std::logic_error("Numeric literal not representable as bit");
            }

            value = digit == L'1';
        }

        return ValueExpression(bit_value{.m_value = value});
    }
    static Expression ReduceTuple(const tuple& value,ExecutionContext& context)
    {
        auto entries = value.m_entries | std::views::transform([&](const auto& entry){return Reduce(entry, context);}) | std::ranges::to<std::vector>();
        return ValueExpression(tuple{.m_entries = std::move(entries)});
    }
    static std::optional<std::size_t> GetBitSize(const Expression& type)
    {
        if (type.Is<ValueExpression, bit_type>())
            return 1;

        if (const auto* t = type.As<ValueExpression, tuple>())
        {
            std::size_t size = 0;

            for (const auto& entry : t->m_entries)
            {
                const auto entrySize = GetBitSize(entry);

                if (!entrySize)
                    return std::nullopt;

                size += *entrySize;
            }

            return size;
        }

        return std::nullopt;
    }
    static bool MatchesType(const Expression& value,const Expression& type)
    {
        if (type.Is<ValueExpression, bit_type>())
            return value.Is<ValueExpression, bit_value>();

        if (type.Is<ValueExpression, type_type>())
        {
            const auto* v = value.As<ValueExpression>();
            return v && v->IsTypeValue();
        }

        if (const auto* t = type.As<ValueExpression, tuple>())
        {
            const auto* v = value.As<ValueExpression, tuple>();

            if (!v || v->m_entries.size() != t->m_entries.size())
                return false;

            for (std::size_t i = 0; i < t->m_entries.size(); ++i)
            {
                if (!MatchesType(v->m_entries[i],t->m_entries[i]))
                    return false;
            }

            return true;
        }

        return false;
    }
};


}