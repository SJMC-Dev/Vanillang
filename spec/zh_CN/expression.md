# Vanillang 表达式

## 概述

Vanillang 有多种表达式类别，表达式始终有值。
类型名和作用域解析操作在语法层面上虽然要按照表达式处理，但语义上不是表达式，它们只是表达式中的一部分组成。

注：

- 关于表达式能否位于赋值语句的左边，参考[语句部分](./statement.md)
- 函数实参、二元表达式和列表字面量中的求值顺序始终从左到右，复合标签字面量按先序遍历求值。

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

指由单个字面量构成的表达式，字面量的语法规范及其类型参考[字面量部分](./literal.md)。字面量表达式一定有类型和值。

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
@r[team = "red", gamemode = "creative"]
true
false
```

### 关键字表达式

指单个关键字构成的表达式，参考下表：

| 关键字    | 作用                                                                                      |
| --------- | ----------------------------------------------------------------------------------------- |
| `this`    | 表示当前自定义类型的实例，只能在实例方法、构造器和运算符重载的函数体中使用                |
| `super`   | 表示当前类的基类实例                                                                      |
| `none`    | 表示一个空值，由于 `Optional<T: type>` 是泛型类型，因此 `none` 的具体类型要在上下文中确定 |
| `callee`  | 表示当前函数本身，不能在构造器中使用                                                      |
| `version` | 表示当前构建的目标游戏版本的常量表达式，`string` 类型                                     |

### 标识符表达式

指单个标识符构成的表达式，可以是变量和函数，可以携带泛型参数。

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

| 运算符 | 左操作数类型               | 右操作数类型               | 表达式类型                 | 表达式的值                 |
| ------ | -------------------------- | -------------------------- | -------------------------- | -------------------------- |
| `+`    | `int`、`float` 或 `string` | `int`、`float` 或 `string` | `int`、`float` 或 `string` | 两操作数的和或字符串的拼接 |
| `-`    | `int` 或 `float`           | `int` 或 `float`           | `int` 或 `float`           | 两操作数的差               |
| `*`    | `int` 或 `float`           | `int` 或 `float`           | `int` 或 `float`           | 两操作数的乘积             |
| `/`    | `int` 或 `float`           | `int` 或 `float`           | `float`                    | 两操作数的商               |
| `//`   | `int`                      | `int`                      | `int`                      | 两操作数整除，结果向下取整 |
| `%`    | `int`                      | `int`                      | `int`                      | 左操作数取余右操作数的值   |
| `**`   | `int` 或 `float`           | `int` 或 `float`           | `int` 或 `float`           | 左操作数的右操作数次方     |

注：

- 由于 Mojang 不提供 64 位原生算子，因此 Vanillang 暂时无法实现 64 位数值类型的运算，上述所有类型均不含 `long` 和 `double`
- 数值运算的表达式类型是左右操作数的公共类型，需要注意加法表达式中操作数含有 `string` 时是字符串拼接

### 比较类

| 运算符 | 左操作数类型       | 右操作数类型       | 表达式类型  | 表达式的值                                          |
| ------ | ------------------ | ------------------ | ----------- | --------------------------------------------------- |
| `==`   | 基本类型和枚举类型 | 基本类型和枚举类型 | `bool`      | `true` 或 `false`                                   |
| `!=`   | 基本类型和枚举类型 | 基本类型和枚举类型 | `bool`      | `false` 或 `true`                                   |
| `===`  | 引用类型           | 引用类型           | `bool`      | `true` 或 `false`                                   |
| `!==`  | 引用类型           | 引用类型           | `bool`      | `false` 或 `true`                                   |
| `>`    | `int` 和 `float`   | `int` 和 `float`   | `bool`      | `true` 或 `false`                                   |
| `<`    | `int` 和 `float`   | `int` 和 `float`   | `bool`      | `true` 或 `false`                                   |
| `>=`   | `int` 和 `float`   | `int` 和 `float`   | `bool`      | `true` 或 `false`                                   |
| `<=`   | `int` 和 `float`   | `int` 和 `float`   | `bool`      | `true` 或 `false`                                   |
| `<=>`  | `int` 和 `float`   | `int` 和 `float`   | `Ordering?` | 可比较时为 `Ordering` 枚举实例，无法比较时为 `none` |

注：

- 对枚举类型使用 `==` 或 `!=` 表示比较枚举成员类型和按声明顺序依次比较关联值，如果左右表达式均为枚举类型，则要求 `==` 对所有枚举成员的关联值可用；如果有一侧是枚举成员，则要求 `==` 对该成员的所有关联值可用
- `==`、`!=`、`===` 和 `!==` 的左右操作数必须有公共类型，此处不考虑到 `string` 的隐式转换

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

| 运算符 | 操作数类型/类别                      | 表达式类型                                                     | 表达式的值                                                     |
| ------ | ------------------------------------ | -------------------------------------------------------------- | -------------------------------------------------------------- |
| `()`   | 不一定是表达式，是表达式时必须可调用 | 函数的返回类型、基本类型或被构造的对象类型                     | 对应的返回值                                                   |
| `[]`   | `string`、`list`、`dict`             | 对于 `string` 是 `string?`，对于 `list` 和 `dict` 取决于上下文 | 对于 `string`，成功时为 `Some(value: string)`，失败时为 `None` |
| `.`    | 适用于任意能访问成员的标识符         | 取决于被访问的成员                                             | 取决于被访问的成员                                             |
| `?.`   | `Optional<T: type>`                  | 被访问的成员对应的可选类型，链式调用时始终以最后的成员为准     | 操作数非空时为 `Some(value: U)`，为空时为 `None`               |

注：

- 可调用类型指的是函数类型和实现了调用运算符重载的自定义类型
- 如果调用表达式操作数是一个结构体、类或枚举成员名，那么整个表达式对应的操作为调用相应类型的构造器或实例化枚举成员，返回一个新对象
- 如果调用表达式操作数是一个基本类型名，那么整个表达式对应的操作为显式类型转换到基本类型
- 特别地，`super()` 表示调用基类的构造器，只能在构造器的函数体中使用，括号内应该传入构造器参数，该调用是静态绑定的
- 特别地，`version()` 表示判断指定的版本是否覆盖当前构建的目标版本，返回 `bool` 常量，参数必须是一个 `string` 类型的常量表达式，不符合版本或版本范围格式时报编译错误
- 下标访问表达式位于赋值语句左边作为赋值目标时，表达式本身没有值，后续提到的返回值不包含这种情况
- 下标访问表达式用于 `string` 时，可以接收 `int` 得到单个字符，也可以接收 `Range<int>`，表示切片操作，两种操作均返回 `string?`
- 下标访问表达式用于 `list` 时，可以接收 `int` 获取单个元素，不支持切片操作
- 下标访问表达式用于 `dict` 时，可以接收 `string` 获取单个键对应的值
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
LogicalAndExpression ::= BitwiseOrExpression ('&&' BitwiseOrExpression)*;
BitwiseOrExpression ::= BitwiseXorExpression ('|' BitwiseXorExpression)*;
BitwiseXorExpression ::= BitwiseAndExpression ('^' BitwiseAndExpression)*;
BitwiseAndExpression ::= EqualityExpression ('&' EqualityExpression)*;
EqualityExpression ::= InstanceofExpression [('==' | '!=' | '===' | '!==') InstanceofExpression];
InstanceofExpression ::= RelationalExpression ['instanceof' Type];
RelationalExpression ::= RangeExpression [('<' | '<=' | '>' | '>=' | '<=>') RangeExpression];
RangeExpression ::= (ShiftExpression ['..' [ShiftExpression]]) | ('..' ShiftExpression);
ShiftExpression ::= AdditiveExpression (('<<' | '>>' | '>>>') AdditiveExpression)*;
AdditiveExpression ::= MultiplicativeExpression (('+' | '-') MultiplicativeExpression)*;
MultiplicativeExpression ::= UnaryExpression (('*' | '/' | '//' | '%') UnaryExpression)*;
UnaryExpression ::= ['!' | '~' | '-' | '+'] ExponentialExpression;
ExponentialExpression ::= PostfixExpression ['**' UnaryExpression];
PostfixExpression ::= PrimaryExpression (MemberAccessPostfix | OptionalChainPostfix | FunctionCallPostfix | SubscriptPostfix)*;
PrimaryExpression ::= '(' Expression ')' | Literal | GenericExpression | PrimitiveType | ExpressionKeyword;
GenericExpression ::= IdentifierExpression ['<' TypeList '>'];
IdentifierExpression ::= Identifier;

MemberAccessPostfix ::= '.' GenericExpression;
OptionalChainPostfix ::= '?.' GenericExpression;
FunctionCallPostfix ::= '(' [ArgumentList] ')';
SubscriptPostfix ::= '[' Expression ']';

ArgumentList ::= Expression (',' Expression)*;
ExpressionKeyword ::= 'this' | 'super' | 'none' | 'callee' | 'version';
```

注：表达式中的泛型参数按照下列规则处理歧义，以实现解析过程不依赖符号。

- 先尝试解析泛型参数列表，其中 `>>` 和 `>>>` 可以拆分为多个 `>`，解析失败则回退
- 最外层的 `>` 由拆分得到且拆分后仍有剩余时，回退
- 否则，满足以下任一条件时视为泛型参数，都不满足则回退：
    - 尖括号内的最外层没有逗号，或当前位置不允许逗号作为分隔符
    - `>` 后面的 token 在表达式中可以位于一个标识符的后面
    - `>` 后面的 token 不能作为表达式的开头
- 回退指回到 `<` 的位置，按照小于运算符解析