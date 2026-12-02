# Vanillang 字面量

Vanillang 的字面量分为简单字面量和复合字面量，其中简单字面量是表示特定值的字符串，复合字面量是通过特定语法组合而成的特殊表达式。

这些是简单字面量：
- 整型字面量
- 浮点字面量
- 布尔字面量
- 字符串字面量（普通字符串、原始字符串）

这些是复合字面量：
- 字符串字面量（格式化字符串）
- 数组字面量
- 列表字面量
- 复合标签字面量
- 选择器字面量

## 整型字面量

表示一个整数，进制取决于前缀，具体类型取决于后缀。
这些例子都是合法的整型字面量：

```vanillang
5
9i
1234
2147483648l
```

整型字面量支持十进制、二进制、八进制和十六进制四种进制：

| 进制     | 前缀 | 合法数字    |
| -------- | ---- | ----------- |
| 十进制   | 无   | [0-9]       |
| 二进制   | `0b` | [01]        |
| 八进制   | `0o` | [0-7]       |
| 十六进制 | `0x` | [0-9a-fA-F] |

整型字面量支持的后缀有下面这些，如果未指定后缀，则默认认为后缀为 `i`：

| 后缀 | 表示类型 |
| ---- | -------- |
| `i`  | `int`    |
| `l`  | `long`   |

注：
- 所有前缀与后缀中的字母均不区分大小写

## 浮点字面量

表示一个浮点数，类型取决于后缀，支持十进制小数与科学记数法两种写法。
浮点字面量必须包含小数点或指数符号 `e`，否则编译器会认定为整型字面量。
这些例子都是合法的浮点字面量：

```vanillang
3.141596f
1.414213562373d
1e3f
3e-4
.1f
2.e1d
```

十进制小数写法中，整数部分和小数部分任一部分为 0 时，可以省略不写，但必须保留小数点。
科学记数法由尾数部分、指数符号 `e` 和指数部分构成，其中尾数部分可以是一个十进制小数或整数，指数部分必须是一个十进制整数，指数部分可以有正负号。

浮点字面量支持的后缀有下面这些，如果未指定后缀，则默认认为后缀为 `f`：

| 后缀 | 表示类型 |
| ---- | -------- |
| `f`  | `float`  |
| `d`  | `double` |

注：
- 所有后缀与指数符号中的字母均不区分大小写。

## 布尔字面量

表示一个 `bool` 类型的值，只能为 `true` 或 `false`。

## 字符串字面量

使用双引号或单引号包围一个字符串，即可构成一个字符串字面量。
这些都是合法的字符串字面量：

```vanillang
"Hello, Vanillang!"
'Minecraft'
f"the value is $(expr)"
f'your gamemode: $(mode)'
r"This is a raw string"
r'This is also a raw string'
```

字符串字面量可以加上前缀，以区分不同表示法：

| 前缀 | 表示法       | 备注                                       |
| ---- | ------------ | ------------------------------------------ |
| 无   | 普通字符串   | 支持转义符                                 |
| `f`  | 格式化字符串 | 支持插值语法；表达式必须可以被转换为字符串 |
| `r`  | 原始字符串   | 不支持转义符                               |

注：
- 前缀不区分大小写。

## 数组字面量

用于表示一个类型为 `array<T>` 的字面常量。
这些都是合法的数组字面量：

```vanillang
[1, 2, 3]
[expr1, expr2, expr3]
```

## 列表字面量

用于表示一个类型为 `list` 的字面常量，每个元素可以具有不同类型。
表示形式与数组一致，类型推断系统仅在无法推断为数组类型的情况下推断为列表，例如：

```vanillang
[expr1, expr2, expr3]
```

## 复合标签字面量

用于表示一个类型为 `dict` 的字面常量，值不支持无引号字符串，键满足广义标识符命名规则时，引号可以省略。
典型的写法如下：

```vanillang
{key1: value1, key2: value2, key3: value3}
{"key1": value1, "key2": value2, "key3": value3}
```


## 选择器字面量

表示一个类型为 `vanillang.types.Selector` 的字面常量，语法类似于原版选择器，但有细微的差异，不能简单地认为是原版指令中的目标选择器语法。
这些都是合法的选择器字面量的写法：

```vanillang
@p
@r
@a
@e
@s
@n
@e[sort="nearest", limit=2]
@p[tag="candidate"]
@a[team!="hider"]
@r[team!=none]
```

注：
- 选择器参数的等号或不等号后面接收的是 Vanillang 表达式，如果需要接收字符串则要加双引号
- 不等于在原版选择器中使用的是 `=!`，在 Vanillang 中，我们使用 `!=`，以确保语法与其他地方保持一致
- 原版选择器部分等号或不等号右边允许留空，在 Vanillang 中，我们使用关键字 `none` 来代替这一语法

---

**附：Vanillang 字面量文法产生式**

```ebnf
Literal ::= Number | String | Boolean | ListLiteral | DictLiteral | Selector;
String ::= StringLiteral [(StringLiteral | Interpolation)*];
Interpolation ::= '$(' Expression ')';
Boolean ::= 'true' | 'false';
ListLiteral ::= '[' [Expression (',' Expression)*] ']';
DictLiteral ::= '{' [DictEntry (',' DictEntry)*] '}';
Selector ::= ('@p' | '@r' | '@a' | '@e' | '@s' | '@n') ['[' SelectorArgumentList ']'];
DictEntry ::= (GeneralizedIdentifier | StringLiteral) ':' Expression;
SelectorArgumentList ::= SelectorArgument (',' SelectorArgument)*;
SelectorArgument ::= GeneralizedIdentifier ('=' | '!=') Expression;
```