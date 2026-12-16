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
class Declaration;

template<typename Self> using ExprGenerator = std::generator<std::conditional_t<std::is_const_v<Self>,const Expression&,Expression&>>;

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
class type_product
{
public:
    Expression* m_parent = nullptr;
    std::vector<Expression> m_entries;
    static const Expression* GetEntryDeclaration(const Expression& entry);
    std::optional<std::string> GetEntryName(std::size_t index) const;
    const Expression* FindNamedEntry(std::string_view name) const;
    // Both layouts must already be reduced, fully named tuple types.
    std::vector<std::size_t> MatchNamedLayout(const value_product& layout) const;

    template<class TT>
    ExprGenerator<TT> GetChildren(this TT& self)
    {
        co_yield std::ranges::elements_of(self.m_entries);
    }
    Expression* GetParent() const { return m_parent; }
    void SetParent(Expression* parent) { m_parent = parent; }

};
class type_sum
{

};
class Type : public xtd::OneOf<empty_type,
                               unit_type,
                               type_product,
                               bit_type,
                               type_type,
                               type_sum>
{
public:
    using xtd::OneOf<empty_type, unit_type, type_product, bit_type, type_type, type_sum>::OneOf;

    std::generator<Expression&> EnumerateMembers()
    {

    }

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
class value_product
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
    std::vector<std::size_t> MatchNamedLayout(const value_product& layout) const;

    template<class TT>
    ExprGenerator<TT> GetChildren(this TT& self)
    {
        co_yield std::ranges::elements_of(self.m_entries);
    }
    Expression* GetParent() const { return m_parent; }
    void SetParent(Expression* parent) { m_parent = parent; }

};
class RuntimeAccumulator
{
    xtd::indirect<Expression> m_type;
    xtd::indirect<Value> m_currentValue;

public:
    template<class TT>
    auto& GetType(this TT& self)
    {
        return *self.m_type;
    }

    template<class TT>
    auto& GetValue(this TT& self)
    {
        return *self.currentValue;
    }


};
class Void
{

};
class BitValue
{
    bool m_value;
public:

    bool IsSet() const
    {
        return m_value;
    }

};

class Value : public xtd::OneOf<UntypedNumeric,
                                lambda_value,
                                value_product,
                                RuntimeAccumulator,
                                Type,
                                Void,
                                BitValue>
{
public:
    using xtd::OneOf<UntypedNumeric,lambda_value, value_product, RuntimeAccumulator, Type, Void, BitValue>::OneOf;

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
    auto& GetCallable(this TT& self)
    {
        return *self.m_callable;
    }

    template<class TT>
    auto& GetArgs(this TT& self)
    {
        return *self.m_args;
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
    auto& GetOperand(this TT& self)
    {
        return *self.m_operand;
    }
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
    enum class Type {Addition, Subtraction, Multiplication};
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
    auto& GetOperand1(this TT& self)
    {
        return *self.m_operand1;
    }
    template<class TT>
    auto& GetOperand2(this TT& self)
    {
        return *self.m_operand2;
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
class WithInvokation final
{
    xtd::indirect<Expression> m_left;
    xtd::indirect<Expression> m_right;

public:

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



};

class Invokation : public xtd::OneOf<RuntimeUnaryOperatorInvokation, RuntimeBinaryOperatorInvokation, ReturnInvokation, TemplateInvokation, NamedInvokation, NamespaceAccessInvokation, MemberLookupInvokation, UnconditionalConversionInvokation, AssignmentInvokation>
{
public:
    using xtd::OneOf<RuntimeUnaryOperatorInvokation, RuntimeBinaryOperatorInvokation, ReturnInvokation, TemplateInvokation, NamedInvokation, NamespaceAccessInvokation, MemberLookupInvokation, UnconditionalConversionInvokation, AssignmentInvokation>::OneOf;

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
    auto& GetVariable(this TT& self)
    {
        return self.m_variable;
    }
    template<class TT>
    auto& GetResultType(this TT& self)
    {
        return self.m_resultType;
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
    std::uint64_t m_identityId;

public:

    Declaration(xtd::indirect<Expression> typeExpression,std::wstring name)
        : m_typeExpression(std::move(typeExpression))
        , m_name(std::move(name))
    {
    }

    template<class TT>
    auto& GetTypeExpression(this TT& self)
    {
        return *self.m_typeExpression;
    }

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
        return self.m_content;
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
    auto& GetCondition(this TT& self)
    {
        return *self.m_condition;
    }

    template<class TT>
    auto& GetTrueCase(this TT& self)
    {
        return *self.m_trueCase;
    }

    template<class TT>
    auto& GetFalseCase(this TT& self)
    {
        return *self.m_falseCase;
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



class Expression : public xtd::OneOf<Declaration,
                                     Invokation,
                                     Value,
                                     SideEffect,
                                     RefName,
                                     BlockExpression,
                                     BrachingExpression,
                                     Eval>
{
public:
    using xtd::OneOf<Declaration, Invokation, Value, SideEffect, RefName, BlockExpression, BrachingExpression, Eval>::OneOf;

    using TDeclaration = Declaration;
    using TInvokation = Invokation;
    using TValueExpression = Value;
    using TSideEffect = SideEffect;
    using TRefName = RefName;
    using TBlockExpression = BlockExpression;
    using TBrachingExpression = BrachingExpression;
    using TEval = Eval;

    using DeclarationRef = std::optional<std::reference_wrapper<const Expression>>;
    using ExecutionPath = std::vector<const Expression*>;
    using ExecutionPaths = std::vector<ExecutionPath>;

    template<class TT>
    Expression* GetParent(this TT& self)
    {
        return self.Invoke([](auto& node) { return node.GetParent();});    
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

    template<class TT>
    const Expression& GetRoot(this TT& self)
    {       
        if (self->GetParent())
            return *self.GetParent()->GetParent();

        return self;
    }
    std::generator<const Expression&> GetPathToRoot() const
    {
        for (auto* p = this; p; p = p->GetParent())
        {
            co_yield *p;
        }
    }
    
    std::optional<const Declaration*> FindConstexprVariable(std::wstring_view name) const 
    {
        if(const auto* decl = this->As<Declaration>())
            if (decl->GetName() == name)
                return decl;

        for (const auto& c : GetChildren())
        {
            if (const auto f = FindConstexprVariable(name))
                return *f;
        }


        if(GetParent())
            return GetParent()->FindConstexprVariable(name);

        return std::nullopt;
    }

    std::optional<Declaration*> FindRuntimeVariable(std::string_view name) const
    {
        const Expression* child = this;

        for (const auto scope : GetPathToRoot())
        {
            if (const auto* l = scope.As<Value, lambda_value>())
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

};

Expression::ExecutionPaths Expression::EnumeratePaths(ExecutionPaths paths) const
{
    if (std::ranges::all_of(paths, &HasReturned))
        return paths;

    if (const auto* b = As<BrachingExpression>())
    {
        ExecutionPaths result;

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

        paths = std::move(result);       
    }    
    else if (Is<BlockExpression>() or Is<Invokation, xtd::TypeCollection<NamedInvokation,ReturnInvokation>>())
    {    
        for (const auto& child : GetChildren())
        {
            paths = child.EnumeratePaths(std::move(paths));
        }        
    }
    else if (const auto* t = As<Value, value_product>(); t && !t->IsTypeTuple())
    {
        for (const auto& entry : t->m_entries)
        {
            paths = entry.EnumeratePaths(std::move(paths));
        }     
    }
    else if (const auto* m = As<Invokation, MemberLookupInvokation>())
    {
        paths = m->GetLeft().EnumeratePaths(std::move(paths));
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
    std::unordered_map<std::wstring, RuntimeAccumulator> m_variables;

public:
    bool Emplace(std::wstring name, Expression value)
    {
        return m_variables.emplace(std::move(name), std::move(value)).second;
    }

    std::optional<RuntimeAccumulator*> Get(std::wstring_view name)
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
    std::optional<RuntimeAccumulator*> Find(std::wstring_view name)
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
        {
            throw std::logic_error("No active call frame");
        }

        return m_stack.back().Emplace(std::move(name), std::move(value));
    }
    
    bool AddNew(std::wstring name, Type type)
    {
        auto type = TemplateInvokation(NamespaceAccessInvokation("sys", "uninitialized"), type);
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
            return ReduceSideEffect(*ref, context);
        
        if (const auto* ref = expression.As<Invokation>())
            return ReduceInvokation(*ref, context);

        if (const auto* ref = expression.As<BlockExpression>())
            return ReduceBlock(*ref, context);

        if (const auto* ref = expression.As<BrachingExpression>())
            return ReduceBranching(*ref, context);

        if (const auto* ref = expression.As<Eval>())
            return ReduceEval(*ref, context);
      
        if (const auto* ref = expression.As<Declaration>())
            return ReduceDeclaration(*ref, context);
      
        if (const auto* ref = expression.As<Value>())
            return ReduceValue(*ref, context);

        return expression;
    }
    static Expression ReduceSideEffect(const SideEffect& sf, ExecutionContext& context)
    {
        auto ref = ReduceReference(sf.GetVariable(),context);

        if (auto stackvariable = ref.As<RuntimeAccumulator>())
        {
            stackvariable->GetType() = Reduce(*sf.GetResultType(),context);
        }
        else
        {
            // error
        }

        return Value(Void());
    }
    static Expression ReduceBlock(const BlockExpression& expr, ExecutionContext& context)
    {
        for (auto& w : expr.GetContent())
        {
            auto stmtresult = Reduce(w, context);

            if (w.Is<Invokation, ReturnInvokation>())
                return stmtresult;
        }

        return Value(Void());
    }
    static Expression ReduceDeclaration(const Declaration& decl, ExecutionContext& context)
    {
        const auto type = Reduce(decl.GetTypeExpression(), context);

        if (type.Is<Value, Type, type_type>())
            return empty_type();

        context.AddNew(decl.GetName(), *type.As<Type>());
        return **context.Find(decl.GetName());
    }
    static Expression ReduceBranching(const BrachingExpression& br, ExecutionContext& context)
    {
        const auto conditionResult = Reduce(br.GetCondition(), context);

        if (const auto* bitValue = conditionResult.As<Value,BitValue>())
            if (bitValue->IsSet())
            {
                Reduce(br.GetTrueCase(), context);
                return Void();
            }


        Reduce(br.GetFalseCase(), context);

        return Void();
    }
    static Expression ReduceWithInvokation(const WithInvokation& i, ExecutionContext& context)
    {
        const auto left =  Reduce(i.GetLeft(),context);
        const auto right = Reduce(i.GetRight(), context);

        if (left.Is<Type>())
        {

        }



    }
    static Expression ReduceUnaryOperatorInvokation(const RuntimeUnaryOperatorInvokation& i, ExecutionContext& context)
    {
        const auto operand = Reduce(i.GetOperand(), context);

    }
    static Expression ReduceBinaryOperatorInvokation(const RuntimeBinaryOperatorInvokation& i, ExecutionContext& context)
    {
        const auto left = Reduce(i.GetOperand1(), context);
        const auto right = Reduce(i.GetOperand2(), context);
    
        // find operator in left or right, consider precedence

    }
    static Expression ReduceReturnInvokation(const ReturnInvokation& i, ExecutionContext& context)
    {
        const auto retValue = Reduce(i.GetReturnExpression(), context);

    }
    static Expression ReduceTemplateInvokation(const TemplateInvokation& t, ExecutionContext& context)
    {
        const auto callable = t.GetCallable();
        const auto args     = t.GetArgs();



    }
    static Expression ReduceNamespaceAccessInvokation(const NamespaceAccessInvokation& t, ExecutionContext& context)
    {
        const auto left     = Reduce(t.GetLeft(), context);
        const auto right    = Reduce(t.GetRight(), context);



    }
    static Expression ReduceInvokation(const Invokation& invokation, ExecutionContext& context)
    {
        if (const auto a = invokation.As<RuntimeUnaryOperatorInvokation>())
        {
            return ReduceUnaryOperatorInvokation(*a, context);
        }

        if (const auto b = invokation.As<RuntimeBinaryOperatorInvokation>())
        {
            return ReduceBinaryOperatorInvokation(*b, context);
        }
        
        if (const auto c = invokation.As<ReturnInvokation>())
        {
            return ReduceReturnInvokation(*c,context);
        }
        
        if (const auto d = invokation.As<TemplateInvokation>())
        {
            return ReduceTemplateInvokation(*d, context);
        }
        
        if (const auto d = invokation.As<NamedInvokation>())
        {
            return ReduceNamedInvocation(*d, context);
        }

        if (const auto d = invokation.As<NamespaceAccessInvokation>())
        {
            return ReduceNamespaceAccessInvokation(*d, context);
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

        if (const auto valueExpression = left.As<Value>())
        {
            //direct lookup;
            if (const auto constexprvalue = left.FindConstexprVariable(*member))
                return **constexprvalue;

            throw std::logic_error("member not found");
        }
        else if (const auto ref = left.As<RefName>())
        {

            if (const auto runtimeValue = context.Find(*member))
            {

            }

            if (const auto constexprvalue = left.FindConstexprVariable(*member))
            {

            }

            throw std::logic_error("member not found");
        }
        else //temporary value
        {
            throw std::logic_error("not yet implemented");
        }

    }
    static Expression ReduceEval(const Eval& eval, ExecutionContext& context)
    {
        const auto result = Reduce(eval.m_expression, context);
        if (not result.IsLiteralEquivalent())
        {
            // error
        }
        
        return result;
    }
    static Expression ReduceValue(const Value& value, ExecutionContext& context)
    {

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
    static Expression ReduceProductType(const type_product& product, ExecutionContext& context)
    {
        std::vector<Expression> entries;
        entries.reserve(product.m_entries.size());

        for (const auto& entry : product.m_entries)
        {
            const auto* declaration = entry.As<Declaration>();

            auto type = declaration
                ? Reduce(declaration->GetDeclaredType(), context)
                : Reduce(entry, context);

            const auto* value = type.As<ValueExpression>();

            if (!value || !value->IsTypeValue())
                throw std::logic_error("Expected product component type");

            if (declaration)
            {
                entries.emplace_back(Declaration(xtd::indirect<Expression>::FromValue(std::move(type)),declaration->GetName()));
            }
            else
            {
                entries.emplace_back(std::move(type));
            }
        }

        return ValueExpression(type_product{ .m_identity = product.m_identity, .m_entries = std::move(entries)});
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
    
    

    static std::optional<std::size_t> GetBitSize(const Expression& type)
    {
        if (type.Is<ValueExpression, bit_type>())
            return 1;

        if (const auto* t = type.As<ValueExpression, value_product>())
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

        if (const auto* t = type.As<ValueExpression, value_product>())
        {
            const auto* v = value.As<ValueExpression, value_product>();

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