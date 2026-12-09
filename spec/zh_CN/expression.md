# Vanillang 表达式

## 概述

Vanillang 有多种表达式类别，首先可以分为有类型表达式和无类型表达式，有类型表达式在类型不为 `void` 时有值。

注：

- 关于表达式能否位于赋值语句的左边，参考 [statement.md](./statement.md)

## 基本表达式

### 括号表达式

一对小括号中间可以是一个表达式，加上这对小括号整体构成括号表达式，它是一种基本表达式，它的值和类型与括号内的表达式保持一致。

示例：

```vanillang
(a + b)
(-1)
("Vanillang")
```

### 字面量表达式

指由单个字面量构成的表达式，字面量的语法规范及其类型参考 [literal.md](./literal.md)。字面量表达式一定有类型和值。

示例：

```vanillang
42
3.14
2.71828d
0b10100
0x3f3f3f3f
0o777
"Hello, world!"
f"Hello, $(player.getName())"
r"This is a raw string"
[1, 2, 3, 4, 5]
[@a, currEntity, "Steve", "Alex"]
{id: "minecraft:oak_log", state: {axis: "y"}}
@r[team="red", gamemode="creative"]
true
false
```

### 关键字表达式

指单个关键字构成的表达式，参考下表：

| 关键字   | 作用                                                                                      |
| -------- | ----------------------------------------------------------------------------------------- |
| `this`   | 表示当前自定义类型的实例，只能在实例方法、构造器和运算符重载的函数体中使用                |
| `super`  | 表示当前类的基类实例                                                                      |
| `none`   | 表示一个空值，由于 `Optional<T: type>` 是泛型类型，因此 `none` 的具体类型要在上下文中确定 |
| `callee` | 表示当前函数本身，不能在构造器中使用                                                      |
| 基本类型 | 参考标识符表达式中声明类别为类型部分的描述                                                |

### 标识符表达式

指单个标识符构成的表达式，它是否有类型，以及有类型是具体是什么，取决于标识符的声明：

| 标识符声明类别 | 是否有类型 | 是否有值 | 备注                               |
| -------------- | ---------- | -------- | ---------------------------------- |
| 变量           | 是         | 是       | -                                  |
| 函数           | 是         | 是       | -                                  |
| 类型           | 否         | 否       | 可以携带泛型参数，遵循类型注解语法 |

## 一元表达式

特指运算符是操作数的前缀的表达式，其中操作数本身是一个表达式。
在没有重载的情况下，一元运算符及其适用类型，以及整个表达式的值和类型见下表：

| 运算符 | 接收类型                           | 表达式类型         | 表达式的值       |
| ------ | ---------------------------------- | ------------------ | ---------------- |
| `+`    | `int`、`float`、`long` 和 `double` | 与操作数类型一致   | 与操作数的值一致 |
| `-`    | `int`、`float`、`long` 和 `double` | 与操作数的类型一致 | 操作数的相反数   |
| `~`    | `int` 和 `bool`                    | 与操作数的类型一致 | 操作数的按位非   |
| `!`    | `bool`                             | `bool`             | 操作数的逻辑非   |

注：

- 一元 `+`、`-` 用于 `long` 和 `double` 时，后面只能是字面量或编译时常量

示例：

```vanillang
+1
+0xff
+num
-5
-num
~0x7fffffff
!(a == b)
```

## 二元表达式

表示同时具有左右两个操作数，运算符作为中缀的表达式，除 `instanceof` 的右操作数是类型注解以外，其余操作数都应该是表达式。
在没有重载的情况下，二元运算符及其适用类型，以及整个表达式的值和类型见下表：

### 算术类

| 运算符 | 左操作数类型               | 右操作数类型       | 表达式类型                                | 表达式的值                 |
| ------ | -------------------------- | ------------------ | ----------------------------------------- | -------------------------- |
| `+`    | `int`、`float` 或 `string` | 必须与左操作数一致 | 与左操作数一致                            | 两操作数的和或字符串的拼接 |
| `-`    | `int` 或 `float`           | 必须与左操作数一致 | 与左操作数一致                            | 两操作数的差               |
| `*`    | `int` 或 `float`           | 必须与左操作数一致 | 与左操作数一致                            | 两操作数的乘积             |
| `/`    | `int` 或 `float`           | `int` 或 `float`   | `float`                                   | 两操作数的商               |
| `//`   | `int`                      | `int`              | `int`                                     | 两操作数整除，结果向下取整 |
| `%`    | `int`                      | `int`              | `int`                                     | 左操作数取余右操作数的值   |
| `**`   | `int` 或 `float`           | `int` 或 `float`   | 左右均为 `int` 时为 `int`，否则为 `float` | 左操作数的右操作数次方     |

注：

- 由于 Mojang 不提供 64 位原生算子，因此 Vanillang 暂时无法实现 64 位数值类型的运算，上述所有类型均不含 `long` 和 `double`

### 比较类

| 运算符 | 左操作数类型                                                | 右操作数类型   | 表达式类型  | 表达式的值                                          |
| ------ | ----------------------------------------------------------- | -------------- | ----------- | --------------------------------------------------- |
| `==`   | `int`、`float`、`bool`、`string`、`list`、`dict` 和枚举类型 | 与左操作数相同 | `bool`      | `true` 或 `false`                                   |
| `!=`   | `int`、`float`、`bool`、`string`、`list`、`dict` 和枚举类型 | 与左操作数相同 | `bool`      | `false` 或 `true`                                   |
| `===`  | 引用类型                                                    | 与左操作数相同 | `bool`      | `true` 或 `false`                                   |
| `!==`  | 引用类型                                                    | 与左操作数相同 | `bool`      | `false` 或 `true`                                   |
| `>`    | `int` 和 `float`                                            | 与左操作数相同 | `bool`      | `true` 或 `false`                                   |
| `<`    | `int` 和 `float`                                            | 与左操作数相同 | `bool`      | `true` 或 `false`                                   |
| `>=`   | `int` 和 `float`                                            | 与左操作数相同 | `bool`      | `true` 或 `false`                                   |
| `<=`   | `int` 和 `float`                                            | 与左操作数相同 | `bool`      | `true` 或 `false`                                   |
| `<=>`  | `int` 和 `float`                                            | 与左操作数相同 | `Ordering?` | 可比较时为 `Ordering` 枚举实例，无法比较时为 `none` |

注：

- 对枚举类型使用 `==` 或 `!=` 只有左边是枚举类型，右边是无参枚举成员时有效，其作用相当于 `instanceof` 或对其取非

### 逻辑运算类

| 运算符 | 左操作数类型 | 右操作数类型 | 表达式类型 | 表达式的值       |
| ------ | ------------ | ------------ | ---------- | ---------------- |
| `&&`   | `bool`       | `bool`       | `bool`     | 两操作数的逻辑与 |
| `\|\|` | `bool`       | `bool`       | `bool`     | 两操作数的逻辑或 |

注：

- 逻辑运算支持短路，当左操作数能够直接决定整个表达式的值时，右操作数不再进行求值

### 位运算类

| 运算符 | 左操作数类型 | 右操作数类型 | 表达式类型 | 表达式的值                              |
| ------ | ------------ | ------------ | ---------- | --------------------------------------- |
| `&`    | `int`        | `int`        | `int`      | 两操作数的按位与                        |
| `\|`   | `int`        | `int`        | `int`      | 两操作数的按位或                        |
| `^`    | `int`        | `int`        | `int`      | 两操作数的按位异或                      |
| `<<`   | `int`        | `int`        | `int`      | 左操作数算术左移 n 位，n 是右操作数的值 |
| `>>`   | `int`        | `int`        | `int`      | 左操作数算术右移 n 位，n 是右操作数的值 |
| `>>>`  | `int`        | `int`        | `int`      | 左操作数逻辑右移 n 位，n 是右操作数的值 |

注：

- 若位移运算的右操作数为负数，则会向反方向位移，但实际应用中强烈不建议这样编写
- Minecraft 指令系统并没有提供原生的位运算算子，编译器会将其编译为乘除运算来达成相同的效果，因此在不考虑 Java 的编译优化的情况下，不能将位运算用于乘除运算的性能优化

### 空值合并

| 运算符 | 左操作数类型        | 右操作数类型 | 表达式类型   | 表达式的值                                     |
| ------ | ------------------- | ------------ | ------------ | ---------------------------------------------- |
| `??`   | `Optional<T: type>` | 非空类型 `T` | 非空类型 `T` | 左操作数非空时为左操作数中的值，否则为右操作数 |

## 后缀表达式

包含函数调用、下标操作和成员访问，在没有重载的情况下，后缀运算符及其适用类型，以及整个表达式的值和类型见下表：

| 运算符 | 操作数类型                                   | 表达式类型                                                 | 表达式的值                                       |
| ------ | -------------------------------------------- | ---------------------------------------------------------- | ------------------------------------------------ |
| `()`   | 可调用类型                                   | 函数的返回类型                                             | 函数的返回值（为 `void` 时无值）                 |
| `[]`   | `string`                                     | `string?`                                                  | 成功时为 `Some(value: string)`，失败时为 `None`  |
| `.`    | 适用于任意能访问成员的标识符，不一定要有类型 | 取决于被访问的成员，不一定有类型                           | 取决于被访问的成员，不一定有值                   |
| `?.`   | `Optional<T: type>`                          | 被访问的成员对应的可选类型，链式调用时始终以最后的成员为准 | 操作数非空时为 `Some(value: U)`，为空时为 `None` |

注：

- 可调用类型指的是函数类型和实现了调用运算符重载的自定义类型。特别地，如果操作数是一个结构体、类或枚举成员名，那么整个表达式对应的操作为调用相应类型的构造器或实例化枚举成员，返回一个新对象；如果操作数是一个基本类型名，那么整个表达式对应的操作为显式类型转换到基本类型
- 特别地，`super()` 表示调用基类的构造器，只能在构造器的函数体中使用，括号内应该传入构造器参数，该调用是静态绑定的
- 函数调用表达式如果有使用 `context=` 传入的命令上下文参数，则该函数必须无返回值，否则调用非法
- 下标访问表达式位于赋值语句左边作为赋值目标时，表达式本身没有值，后续提到的返回值不包含这种情况
- 下标访问表达式用于 `string` 时，可以接收 `int` 得到单个字符，也可以接收 `Range<int>`，表示切片操作，两种操作均返回 `string?`
- 下标访问表达式接收 `int` 时支持负数索引

## 范围表达式

用于创建一个 `Range<T: type>` 类型的对象，在没有重载的情况下，操作数的类型以及整个表达式的值和类型见下表：

| 运算符 | 左操作数类型 | 右操作数类型 | 表达式类型   | 表达式的值   |
| ------ | ------------ | ------------ | ------------ | ------------ |
| `..`   | `int`        | `int`        | `Range<int>` | 表示一个范围 |

注：

- 操作数类型为 `int` 时，左右操作数可以至多省略一个，当左操作数被省略时，结果所表示的最小值即为 `int` 类型的最小值；当右操作数被省略时，结果所表示的最大值即为 `int` 类型的最大值

## 条件表达式

用于按条件返回一个表达式的值，参考下表：

| 运算符 | 条件类型 | `true` 分支表达式类型 | `false` 分支表达式类型 | 表达式的值         |
| ------ | -------- | --------------------- | ---------------------- | ------------------ |
| `?:`   | `bool`   | 不限                  | 与 `true` 分支相同     | 与 `true` 分支相同 |

---

**附：Vanillang 表达式文法产生式**

```ebnf
Expression ::= ConditionalExpression;
ConditionalExpression ::= NullishCoalescingExpression ['?' Expression ':' Expression];
NullishCoalescingExpression ::= LogicalOrExpression ['??' NullishCoalescingExpression];
LogicalOrExpression ::= LogicalAndExpression ('||' LogicalAndExpression)*;
LogicalAndExpression ::= EqualityExpression ('&&' EqualityExpression)*;
EqualityExpression ::= InstanceofExpression (('==' | '!=' | '===' | '!==') InstanceofExpression)*;
InstanceofExpression ::= RelationalExpression ['instanceof' Type];
RelationalExpression ::= RangeExpression (('<' | '<=' | '>' | '>=' | '<=>') RangeExpression)*;
RangeExpression ::= (BitwiseOrExpression ['..' [BitwiseOrExpression]]) | ('..' BitwiseOrExpression);
BitwiseOrExpression ::= BitwiseXorExpression ('|' BitwiseXorExpression)*;
BitwiseXorExpression ::= BitwiseAndExpression ('^' BitwiseAndExpression)*;
BitwiseAndExpression ::= ShiftExpression ('&' ShiftExpression)*;
ShiftExpression ::= AdditiveExpression (('<<' | '>>' | '>>>') AdditiveExpression)*;
AdditiveExpression ::= MultiplicativeExpression (('+' | '-') MultiplicativeExpression)*;
MultiplicativeExpression ::= UnaryExpression (('*' | '/' | '//' | '%') UnaryExpression)*;
UnaryExpression ::= ['!' | '~' | '-' | '+'] ExponentialExpression;
ExponentialExpression ::= PostfixExpression ['**' UnaryExpression];
PostfixExpression ::= PrimaryExpression (MemberAccessPostfix | OptionalChainPostfix | FunctionCallPostfix | SubscriptPostfix)*;
PrimaryExpression ::= '(' Expression ')' | Literal | GenericExpression | PrimitiveType | ExpressionKeyword;
GenericExpression ::= IdentifierExpression [GenericPostfix];
IdentifierExpression ::= Identifier;

MemberAccessPostfix ::= '.' GenericExpression;
OptionalChainPostfix ::= '?.' GenericExpression;
FunctionCallPostfix ::= '(' [ArgumentList] ')';
SubscriptPostfix ::= '[' Expression ']';
GenericPostfix ::= '<' TypeList '>';

ArgumentList ::= (Expression (',' Expression)* [',' 'context' '=' DictLiteral]) | ('context' '=' DictLiteral);
ExpressionKeyword ::= 'this' | 'super' | 'none' | 'callee';
```

注：表达式中的泛型参数按照下列规则处理歧义，以实现解析过程不依赖符号。

- 先尝试解析泛型参数列表，其中 `>>` 和 `>>>` 可以拆分为多个 `>`，解析失败则回退
- 最外层的 `>` 由拆分得到且拆分后仍有剩余时，回退
- 否则，满足以下任一条件时视为泛型参数，都不满足则回退：
    - `>` 后面是换行符或文件结尾
    - `>` 后面的 token 是 `(`、`[` 或 `{`
    - `>` 后面的 token 不能作为表达式的开头
- 回退指回到 `<` 的位置，按照小于运算符解析