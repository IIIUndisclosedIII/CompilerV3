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
class Value;

class Node
{
    Expression* m_parent;
public:
    template<class TT>
    auto* GetParent(this TT& self)
    {
        return self.m_parent;
    }

    void SetParent(Expression* parent)
    {
        m_parent = parent;
    }

};
template<class TT>
class DifferentiateNode
{
public:
    template<class T>
    auto* GetParent(this T& self)
    {
        return self.Invoke([](auto& s) { return s.GetParent(); });
    }

    void SetParent(Expression* parent)
    {
        return ((TT*)(this))->Invoke([=](auto& s) { s.SetParent(parent); });
    }

};

template<typename Self> using ExprGenerator = std::generator<std::conditional_t<std::is_const_v<Self>,const Expression&,Expression&>>;

class empty_type : public Node
{
public:

    template<class TT>
    ExprGenerator<TT> GetChildren(this TT& self)
    {
        co_return;
    }

};
class unit_type : public Node
{
    public:
    template<class TT>
    ExprGenerator<TT> GetChildren(this TT& self)
    {
        co_return;
    }
};
class type_type : public Node
{
    public:

    template<class TT>
    ExprGenerator<TT> GetChildren(this TT& self)
    {
        co_return;
    }
};
class label_type : public Node
{
public:
    
    template<class TT>
    ExprGenerator<TT> GetChildren(this TT& self)
    {
        co_return;
    }

};
class eref_type : public Node
{
    public:
    xtd::indirect<Expression> m_type;


    template<class TT>
    ExprGenerator<TT> GetChildren(this TT& self)
    {
        co_yield *self.m_type;
    }
};
class borrowed_type : public Node
{
public:
    xtd::indirect<Expression> m_type;

    template<class TT>
    ExprGenerator<TT> GetChildren(this TT& self)
    {
        co_yield *self.m_type;
    }
};
class bit_type final : public Node
{
public:

    template<class TT>
    ExprGenerator<TT> GetChildren(this TT& self)
    {
        co_return;
    }
};
class type_product : public Node
{
public:
    std::vector<Expression> m_entries;
    template<class TT>
    ExprGenerator<TT> GetChildren(this TT& self)
    {
        co_yield std::ranges::elements_of(self.m_entries);
    }
};
class type_sum : public Node
{
public:
    template<class TT>
    ExprGenerator<TT> GetChildren(this TT& self)
    {
        co_return;
    }

};
class Type : public xtd::OneOf<empty_type,
                               unit_type,
                               type_product,
                               bit_type,
                               type_type,
                               type_sum>, public DifferentiateNode<Type>
{
public:
    using xtd::OneOf<empty_type, unit_type, type_product, bit_type, type_type, type_sum>::OneOf;


    template<class TT>
    ExprGenerator<TT> GetChildren(this TT& self)
    {
        return self.Invoke([](auto&& p) {return p.GetChildren(); });
    }
};

class lambda_value : public Node
{
    std::vector<Expression> m_parameters;
    xtd::indirect<Expression> m_returnType;
    std::vector<Expression> m_effects;
    xtd::indirect<Expression> m_body;
    std::vector<Expression> m_genericParameters;

public:

    lambda_value(std::vector<Expression> parameters,
                 xtd::indirect<Expression> returnType,
                 std::vector<Expression> effects,
                 xtd::indirect<Expression> body,
                 std::vector<Expression> genericPar)
        : m_parameters(std::move(parameters))
        , m_returnType(std::move(returnType))
        , m_effects(std::move(effects))
        , m_body(std::move(body))
        , m_genericParameters(std::move(genericPar))
    {
    }

    template<class TT>
    auto& GetParameters(this TT& self)
    {
        return self.m_parameters;
    }

    template<class TT>
    auto& GetReturnType(this TT& self)
    {
        return *self.m_returnType;
    }

    template<class TT>
    auto& GetEffects(this TT& self)
    {
        return self.m_effects;
    }

    template<class TT>
    auto& GetBody(this TT& self)
    {
        return *self.m_body;
    }

    template<class TT>
    auto& GetGenericParameters(this TT& self)
    {
        return self.m_genericParameters;
    }


    template<class TT>
    ExprGenerator<TT> GetChildren(this TT& self)
    {
        co_yield std::ranges::elements_of(self.m_genericParameters);
        co_yield std::ranges::elements_of(self.m_parameters);
        co_yield *self.m_returnType;
        co_yield std::ranges::elements_of(self.m_effects);
        co_yield *self.m_body;
    }
};

class UntypedNumeric : public Node
{
public:
    std::wstring m_value;

    UntypedNumeric(std::wstring s)
        : m_value(std::move(s))
    {

    }

    template<class TT>
    ExprGenerator<TT> GetChildren(this TT& self)
    {
        co_return;
    }
};
class value_product : public Node
{
    std::vector<Expression> m_entries;
public:

    template<class TT> 
    auto& GetEntries(this TT& self)
    {
        return self.m_entries;
    }

    template<class TT>
    ExprGenerator<TT> GetChildren(this TT& self)
    {
        co_yield std::ranges::elements_of(self.m_entries);
    }
};

class RuntimeAccumulator : public Node
{
    xtd::indirect<nsExpression::Expression> m_type;
    xtd::indirect<nsExpression::Value> m_currentValue;

public:
    
    RuntimeAccumulator(xtd::indirect<nsExpression::Expression> type, xtd::indirect<nsExpression::Value> curVal)
        : m_type(type)
        , m_currentValue(curVal)
    {
    }

    template<class TT>
    
    ExprGenerator<TT> GetChildren(this TT& self)
    {
        co_yield *self.m_type;
        Expression exp = *self.m_currentValue;
        co_yield exp;
    }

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

class unit_value : public Node
{
public:
    template<class TT>
    ExprGenerator<TT> GetChildren(this TT& self)
    {
        co_return;
    }

};
class BitValue : public Node
{
    bool m_value;
public:

    template<class TT>
    ExprGenerator<TT> GetChildren(this TT& self)
    {
        co_return;
    }
    explicit BitValue(bool value)
    : m_value(value)
    {

    }
    bool IsSet() const
    {
        return m_value;
    }
    bool IsUnset() const
    {
        return not m_value;
    }
};

class IntrinsicNand : public Node
{
public:
    template<class TT>
    ExprGenerator<TT> GetChildren(this TT& self){ co_return;}
};

class IntrinsicValue : public xtd::OneOf<IntrinsicNand>, public DifferentiateNode<IntrinsicValue>
{
public:

    using xtd::OneOf<IntrinsicNand>::OneOf;

    template<class TT>
    ExprGenerator<TT> GetChildren(this TT& self)
    {
        return self.Invoke([](auto& p) {return p.GetChildren(); });
    }


};

class Value : public xtd::OneOf<UntypedNumeric,
                                lambda_value,
                                value_product,
                                RuntimeAccumulator,
                                Type,
                                unit_value,
                                BitValue,
                                IntrinsicValue>, public DifferentiateNode<Value>
{
public:
    using xtd::OneOf<UntypedNumeric,lambda_value, value_product, RuntimeAccumulator, Type, unit_value, BitValue, IntrinsicValue>::OneOf;

    template<class TT>
    ExprGenerator<TT> GetChildren(this TT& self)
    {
        return self.Invoke([](auto&& p) {return p.GetChildren(); });
    }
};

class ReturnInvokation final : public Node
{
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

    template<class TT>
    auto& GetReturnExpression(this TT& self)
    {
        return *self.m_returnExpression;
    }

};


class TemplateInvokation final : public Node
{
      xtd::indirect<Expression> m_callable;
      std::vector<Expression> m_args;

public:
    TemplateInvokation(xtd::indirect<Expression> callable, std::vector<Expression> args)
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
        return self.m_args;
    }


    template<class TT>
    ExprGenerator<TT> GetChildren(this TT& self)
    {
        co_yield *self.m_callable;
        co_yield std::ranges::elements_of(self.m_args);
    }

};


class NamedInvokation final : public Node
{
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
};



class TypeLevelAccessInvokation final : public Node
{
    xtd::indirect<nsExpression::Expression> m_left;
    xtd::indirect<nsExpression::Expression> m_right;

public:
    TypeLevelAccessInvokation(xtd::indirect<nsExpression::Expression> left, xtd::indirect<nsExpression::Expression> right)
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
};

class MemberLookupInvokation final : public Node
{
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

};

class RuntimeUnaryOperatorInvokation final : public Node
{
public:
    enum class Type { Negation };

private:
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
};

class RuntimeBinaryOperatorInvokation final : public Node
{
public:
    enum class Type {Addition, Subtraction, Multiplication};
private:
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

};

class UnconditionalConversionInvokation final : public Node
{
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

};
class AssignmentInvokation final : public Node
{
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

};
class WithInvokation final : public Node
{
    xtd::indirect<Expression> m_left;
    xtd::indirect<Expression> m_right;

public:

    WithInvokation(xtd::indirect<Expression> left,xtd::indirect<Expression> right)
        : m_left(left)
        , m_right(right)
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



};
class Invokation : public xtd::OneOf<RuntimeUnaryOperatorInvokation,
                                     RuntimeBinaryOperatorInvokation,
                                     ReturnInvokation,
                                     TemplateInvokation,
                                     NamedInvokation,
                                     TypeLevelAccessInvokation,
                                     MemberLookupInvokation, 
                                     UnconditionalConversionInvokation,
                                     AssignmentInvokation,
                                     WithInvokation>
{
public:
    using xtd::OneOf<RuntimeUnaryOperatorInvokation,
                     RuntimeBinaryOperatorInvokation,
                     ReturnInvokation,
                     TemplateInvokation,
                     NamedInvokation,
                     TypeLevelAccessInvokation,
                     MemberLookupInvokation,
                     UnconditionalConversionInvokation,
                     AssignmentInvokation,
                     WithInvokation>::OneOf;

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
class RefName final : public std::wstring, public Node
{
public:
    
    RefName(std::wstring w)
        : std::wstring(std::move(w))
    {

    }
    template<class TT>
    ExprGenerator<TT> GetChildren(this TT& self)
    {
        co_return;
    }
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
class Declaration final : public Node
{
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

};
class BlockExpression final : public Node
{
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


};
class BrachingExpression final : public Node
{
private:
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
};
class Eval final : public Node
{
    xtd::indirect<Expression> m_expression;
public:
    Eval(xtd::indirect<Expression> expr)
        : m_expression(std::move(expr))
    {

    }

    template<class TT>
    auto& GetExpression(this TT& self)
    {
        return *self.m_expression;
    }

    template<class TT>
    ExprGenerator<TT> GetChildren(this TT& self)
    {
        co_yield *self.m_expression;
    }
};
class Expression : public xtd::OneOf<Declaration,
                                     Invokation,
                                     Value,
                                     SideEffect,
                                     RefName,
                                     BlockExpression,
                                     BrachingExpression,
                                     Eval>, public DifferentiateNode<Expression>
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
            if (const auto f = c.FindConstexprVariable(name))
                return *f;
        }


        if(GetParent())
            return GetParent()->FindConstexprVariable(name);

        return std::nullopt;
    }

    Expression::ExecutionPaths EnumeratePaths(ExecutionPaths paths) const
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
    else if (const auto* t = As<Value, value_product>(); t /* && !t->IsTypeTuple() */ )
    {
        for (const auto& entry : t->GetEntries())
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

                return nsExpression::Expression::TInvokation(TypeLevelAccessInvokation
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

        nsExpression::lambda_value l(args,Ptr::FromValue(nsExpression::RefName(L"auto")),{},Ptr::FromValue(nsExpression::BlockExpression(std::move(body))),{});

        return nsExpression::Value(l);
    }

    static nsExpression::Expression FromSemantics(const nsContextFree::ISemantics::TNumeric& s)
    {        
        return nsExpression::Value(nsExpression::UntypedNumeric(s.m_literal.m_digits));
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
    std::optional<RuntimeAccumulator*> Get(std::wstring_view name)
    {
        auto& variables = m_variables;

        if (auto it = variables.find(std::wstring(name)); it != variables.end())
            return &it->second;

        return std::nullopt;
    }
    bool AddNew(std::wstring name, Type type)
    {
        static const auto uninittype = TypeLevelAccessInvokation(xtd::indirect<nsExpression::Expression>::FromValue(RefName(L"sys")),xtd::indirect<nsExpression::Expression>::FromValue(RefName(L"uninitialized")));
        auto initType = TemplateInvokation(xtd::indirect<nsExpression::Expression>::FromValue(uninittype), { Expression(Value(type)) });

        m_variables.emplace(std::move(name),
            RuntimeAccumulator(xtd::indirect<nsExpression::Expression>::FromValue(initType),
                               xtd::indirect<nsExpression::Value>::FromValue(Value(unit_value())))); // not yet done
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
    
    template<class TT>
    auto& GetFrame(this TT& self)
    {
        return self.m_stack.back();
    }
    
    auto& PushFrame()
    {
        return m_stack.emplace_back();
    }

    void Ret()
    {
        m_stack.pop_back();
    }
};

class TypeBuilder
{
    static std::uint64_t typeid_;

public:
    static Type Empty()
    {
        return empty_type();
    }
    static Type Unit()
    {
        return unit_type();
    }

    static Expression WithField(Expression base, Type type, std::wstring name)
    {
        Declaration decl(xtd::indirect<Expression>::FromValue(type), name);
        WithInvokation with(xtd::indirect<Expression>::FromValue(base), xtd::indirect<Expression>::FromValue(type));
        return Expression(Invokation(with));
    }

    static Expression WithConstexprFieldAndInit(Expression base, Type type, std::wstring name, Expression value)
    {
        Declaration decl(xtd::indirect<Expression>::FromValue(type), name);
        AssignmentInvokation assign (xtd::indirect<Expression>::FromValue(Expression(decl)),xtd::indirect<Expression>::FromValue(Expression(value)));
        WithInvokation with(xtd::indirect<Expression>::FromValue(base), xtd::indirect<Expression>::FromValue(assign));
        return Expression(Invokation(with));
    }

    static Type MakeLambdaLikeType(std::vector<Expression> generics, std::vector<Expression> args, Expression retType)
    {
        WithConstexprFieldAndInit(Unit(),);
    }
    
    static Expression MakeTupleLikeType(std::span<Type> types, std::span<std::wstring> names)
    {
        Expression empty = Unit();
        for (const auto& [t, n] : std::views::zip(types, names))
        {
            empty = WithField(empty, t, n);
        }
        return empty;
    };

    static Type MakeVariantLikeType(std::span<Expression> elements)
    {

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

        if (auto stackvariable = ref.As<Value,RuntimeAccumulator>())
        {
            stackvariable->GetType() = Reduce(*sf.GetResultType(),context);
        }
        else
        {
            // error
        }

        return Value(unit_value());
    }
    static Expression ReduceBlock(const BlockExpression& expr, ExecutionContext& context)
    {
        for (auto& w : expr.GetContent())
        {
            auto stmtresult = Reduce(w, context);

            if (w.Is<Invokation, ReturnInvokation>())
                return stmtresult;
        }

        return Value(unit_value());
    }
    static Expression ReduceDeclaration(const Declaration& decl, ExecutionContext& context)
    {
        const auto type = Reduce(decl.GetTypeExpression(), context);

        if (type.Is<Value, Type, type_type>())
            return empty_type();

        context.GetFrame().AddNew(decl.GetName(), *type.As<Value,Type>());
        return **context.Find(decl.GetName());
    }
    static Expression ReduceBranching(const BrachingExpression& br, ExecutionContext& context)
    {
        const auto conditionResult = Reduce(br.GetCondition(), context);

        if (const auto* bitValue = conditionResult.As<Value,BitValue>())
            if (bitValue->IsSet())
            {
                Reduce(br.GetTrueCase(), context);
                return unit_value();
            }


        Reduce(br.GetFalseCase(), context);

        return unit_value();
    }
    static Expression ReduceWithInvokation(const WithInvokation& i, ExecutionContext& context)
    {
        const auto left =  Reduce(i.GetLeft(),context);
        const auto right = Reduce(i.GetRight(), context);

        if (left.Is<Value,Type>())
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
    static Expression ReduceNamespaceAccessInvokation(const TypeLevelAccessInvokation& t, ExecutionContext& context)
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

        if (const auto d = invokation.As<TypeLevelAccessInvokation>())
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
        const auto result = Reduce(eval.GetExpression(), context);

//        if (not result.IsLiteralEquivalent())
        {
            // error
        }
        
        return result;
    }
    static Expression ReduceLambda(const lambda_value& l, ExecutionContext& context)
    {

    }
    static Expression ReduceValue(const Value& value, ExecutionContext& context)
    {
        if (const auto lambda = value.As<lambda_value>())
        {
            auto generics = lambda->GetGenericParameters() | std::views::transform([&](auto& p) {return Reduce(p, context); }) | std::ranges::to<std::vector>();
            auto args     = lambda->GetParameters() | std::views::transform([&](auto& p) {return Reduce(p, context); }) | std::ranges::to<std::vector>();
            auto retType = Reduce(lambda->GetReturnType(), context);
            const auto lambdaType = TypeBuilder::MakeLambdaLikeType(generics, args, retType);
            return lambdaType; //function ptr
        }
    }
    static Expression ReduceReference(const RefName& ref, ExecutionContext& context)
    {
        if (const auto optVariable = context.Find(ref))
            return **optVariable;

        Expression(ref).FindConstexprVariable(ref);
        return ref;
    }
    static Expression ReduceLambdaInvocation(const lambda_value& lambda, const std::vector<Expression>& args, ExecutionContext& context)
    {
        const auto rlambda = Reduce(lambda, context);
        auto& frame = context.PushFrame();

        for (const auto& [parameter, arg] : std::views::zip(rlambda.As<Value,lambda_value>()->GetParameters(), args))
        {
            if (auto decl = parameter.As<Declaration>())
            {
                frame.AddNew(decl->GetName(), *Reduce(decl->GetTypeExpression(),context).As<Value,Type>());

                ReduceAssignment(AssignmentInvokation
                (
                    xtd::indirect<nsExpression::Expression>::FromValue(Expression(RefName(decl->GetName()))),
                    xtd::indirect<nsExpression::Expression>::FromValue(arg)
                ),context);

            }
        }

        const auto block = rlambda.As<Value,lambda_value>()->GetBody();
        const auto returnType = Reduce(rlambda.As<Value,lambda_value>()->GetReturnType(), context);
        const auto result = Reduce(block, context);

        context.Ret();
        return result;
    }
    static Expression ReduceNamedInvocation(const NamedInvokation& call,ExecutionContext& context)
    {
        const auto callable = Reduce(call.GetCallable(), context);

        auto args = call.GetArguments() | std::views::transform([&](const auto& arg) {return Reduce(arg, context);}) | std::ranges::to<std::vector>();

        if (const auto* intrinsic = callable.As<Value, IntrinsicValue>())
            return ReduceIntrinsic(*intrinsic, args, context);

        if (const auto* lambda = callable.As<Value, lambda_value>())
            return ReduceLambdaInvocation(*lambda, args, context);
        
        if (const auto* nand = callable.As<Value, IntrinsicValue, IntrinsicNand>())
            return ReduceIntrinsicInvokation(*nand, call, context);

        throw std::logic_error("Unsupported callable");
    }
    static Expression ReduceIntrinsicInvokation(IntrinsicNand perk, const NamedInvokation& call, ExecutionContext& context)
    {
        auto args = call.GetArguments() | std::views::transform([&](const auto& arg) {return Reduce(arg, context); }) | std::ranges::to<std::vector>();

        const auto a1 = args[0].As<Value, BitValue>();
        const auto a2 = args[1].As<Value, BitValue>();

        return BitValue(not (a1->IsSet() and a2->IsSet()));
    }
    static Expression ReduceIntrinsic(const IntrinsicValue& function,const std::vector<Expression>& args, ExecutionContext& context)
    {
        throw std::logic_error("Unknown intrinsic");
    }
    static Expression ReduceAssignment(const AssignmentInvokation& call, ExecutionContext& context)
    {
        const auto left  = Reduce(call.GetLeft(), context);
        const auto right = Reduce(call.GetRight(), context);

        return Value(unit_type{});
    }
    static Expression ReduceProductType(const type_product& product, ExecutionContext& context)
    {
        std::vector<Expression> entries;
        entries.reserve(product.m_entries.size());

        for (const auto& entry : product.m_entries)
        {
            Reduce(entry, context);
        }

        return Value(type_product{ .m_entries = entries });
    }
    static Expression ReduceUnconditionalConversion(const UnconditionalConversionInvokation& call, ExecutionContext& context)
    {
        const auto source = Reduce(call.GetLeft(), context);
        const auto target = Reduce(call.GetRight(), context);

        if (const auto* number = source.As<Value, UntypedNumeric>())
        {
            if (target.Is<Value, Type, bit_type>())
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

        return Value(BitValue(value));
    }
    static std::optional<std::size_t> GetBitSize(const Expression& type)
    {
        if (type.Is<Value, Type, bit_type>())
            return 1;

        if (const auto* t = type.As<Value, value_product>())
        {
            std::size_t size = 0;

            for (const auto& entry : t->GetEntries())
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
};



class Representation
{

};

}