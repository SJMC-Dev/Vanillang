# Vanillang 泛型系统

泛型是一种与具体类型无关的类型参数，它用于帮助开发者编写不关心具体类型的代码。

## 泛型函数与泛型类型

泛型系统可以作用于函数与类型，其中泛型函数中的泛型参数在调用时被实例化；泛型类型中的泛型参数在需要表示一个具体类型时被实例化。Vanillang 采用代码生成的方式来实例化泛型。
泛型参数列表的基本语法如下：

```text
<Param1: type[, Param2: type, ..., ParamN: type]>
```

可以声明一个或多个泛型参数，每个参数必须是一个合法的标识符，后面要跟上冒号和 `type` 关键字，这是因为语法上要为远期支持值泛型参数做准备。

---

**附：Vanillang 泛型系统文法产生式**

```ebnf
GenericParameterList ::= GenericParameter (',' GenericParameter)*;
GenericParameter ::= Identifier ':' 'type';
```
