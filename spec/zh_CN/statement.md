# Vanillang 语句

语句是 Vanillang 函数体中的执行单元，Vanillang 支持多种语句。
语句不以分号结尾，默认采用最长前缀匹配原则，当不能再向前匹配时，期望一个换行符、`}` 或 `else`，位于 do-while 语句循环体末尾的语句后面还可以是 `while`。
以下是特殊的完整性规则：

- `break`、`continue` 和 `return` 后面直接跟换行符时视为一条完整的语句
- 函数调用和下标访问两个后缀表达式不允许换行使用，新行开头的小括号或中括号视为新语句的部分
- 新行开头的 `super` 视为新语句的开头
- 带有左操作数的 `..` 后面直接跟换行符时，视为省略右操作数

## 块语句

块语句是使用大括号包围的语句列表，其本身也视为一个语句，块语句拥有自己的作用域，可以带有元数据。
例外：块语句位于控制流语句后面时，不能携带元数据。

示例：

```vanillang
{
    let c = a + b
    return c
}

metadata[experimental] {
    world.freezeTick()
}
```

## 赋值语句

在 Vanillang 中，赋值是一种语句，基本语法如下：

```text
表达式 赋值符号 [try] 表达式
```

相关特性：

- 普通赋值先计算右边再计算左边，复合赋值先计算左边再计算右边
- `try` 不能用于 `??=`
- 复合赋值在语义上等价于二元运算再普通赋值，但左操作数不会重复求值

其中，赋值符号有这些，除了 `=` 是普通赋值以外，其余均为复合赋值：

| 符号   | 作用                                                                 |
| ------ | -------------------------------------------------------------------- |
| `=`    | 普通赋值，将右边赋值给左边                                           |
| `??=`  | 空值合并赋值，左边必须是一个可选类型，仅当左边为空时将右边赋值给左边 |
| `+=`   | `a += b` 等价于 `a = a + b`                                          |
| `-=`   | `a -= b` 等价于 `a = a - b`                                          |
| `*=`   | `a *= b` 等价于 `a = a * b`                                          |
| `/=`   | `a /= b` 等价于 `a = a / b`                                          |
| `//=`  | `a //= b` 等价于 `a = a // b`                                        |
| `%=`   | `a %= b` 等价于 `a = a % b`                                          |
| `**=`  | `a **= b` 等价于 `a = a ** b`                                        |
| `&=`   | `a &= b` 等价于 `a = a & b`                                          |
| `^=`   | `a ^= b` 等价于 `a = a ^ b`                                          |
| `\|=`  | `a \|= b` 等价于 `a = a \| b`                                        |
| `<<=`  | `a <<= b` 等价于 `a = a << b`                                        |
| `>>=`  | `a >>= b` 等价于 `a = a >> b`                                        |
| `>>>=` | `a >>>= b` 等价于 `a = a >>> b`                                      |

赋值语句左边允许以下表达式：

- 标识符表达式，标识符必须为变量
- 成员访问表达式，被访问的成员必须为变量
- 下标表达式，对支持下标的基本类型和实现了 `[]` 的双参数运算符重载的类型有效

示例：

```vanillang
a = b
a ??= b
a += b
a -= b
a *= try foo(b)
a /= b
a //= b
a %= b
a **= b
a &= b
a ^= b
a |= b
a <<= 2
a >>= 2
a >>>= 2
```

注：对下标访问表达式进行赋值操作属于函数调用的语法糖，对于基本类型而言属于特殊语法，对基本类型编写一个编译时不保证成功的下标访问赋值语句会导致数据包非良构

## 表达式语句

表达式自身可以单独作为语句，一个独立的表达式语句前面也可以选择加上 `try` 来进行错误或空值传播。

关于表达式的更多信息参考[表达式部分](./expression.md)

示例：

```vanillang
add(1, 2)
try mayFail()
```

## 变量声明语句

变量声明可以单独作为语句，用于声明当前块级作用域内的局部变量，在语句中，右边的初始化表达式可以加上 `try`。

示例：

```vanillang
let entity = try Entity.fromSelector(@n[type = "minecraft:creeper"])
let time = world.queryCurrentTime()
```

## 常量声明语句

常量声明也可以单独作为语句，用于声明当前块级作用域内的常量，初始化表达式必须符合常量声明的要求。

示例：

```vanillang
const limit = 10
const epsilon = 1e-3
```

## if 语句

if 语句有两种写法：普通 if 语句和 if-let 语句。

### 普通 if 语句

基本语法：

```text
if (表达式) 语句 [else 语句]
```

写法和大多数语言一样，需要注意的是条件表达式的类型只能为 `bool`。

示例：

```vanillang
if (a % 2 == 0) {
    world.print("even")
} else {
    world.print("odd")
}
```

### if-let 语句

基本语法：

```text
if (变量声明) 语句 [else 语句]
```

if-let 语句用于解包一个可选类型的值，变量声明的初始化表达式必须是一个可选类型，其值非空时变量被初始化为被包装的值，并执行 then 分支，否则执行 else 分支。声明的变量仅在 then 分支可用。

示例：

```vanillang
if (let entity = Entity.fromSelector(@e[limit = 1, type = "minecraft:creeper"])) {
    if (let entityData = entity.getData()) {
        world.print(entityData["id"])
    }
}
```

注：

- 条件是编译期常量时，不匹配的分支在编译时直接丢弃，不会进入目标代码中，但仍然会做编译期的检查

## switch 语句

switch 语句是 if 语句的语法糖，有两种类别：表达式匹配和类型匹配，表达式匹配使用普通 switch 语法，类型匹配使用 switch-let 语法。
常量表达式的分支丢弃机制也适用于 switch 语句。

### 表达式匹配

基本语法：

```text
switch (表达式) {
    (case 表达式 -> 语句)+
    [default -> 语句]
}
```

使用表达式匹配的前提是运算符 `==` 适用于表达式的类型。
用法类似于其他语言，每个语句是独立的，不会隐式贯穿。

示例：

```vanillang
switch (value) {
    case 1 -> world.print("one")
    case 2 -> world.print("two")
    default -> {
        world.print("other")
        return
    }
}
```

### 类型匹配

基本语法：

```text
switch (变量声明) {
    (case 类型注解 [when 守卫条件表达式] -> 语句)+
    [default -> 语句]
}
```

用于向下类型匹配，匹配使用 `instanceof` 相同的规则，对应条件下的守卫表达式和语句中变量收窄到该 case 对应的类型。

示例：

```vanillang
switch (let entity = someFuncReturnsAnEntity()) {
    case Player when entity.getHealth().valueOr(0) >= 10 -> {
        world.print("HP is greater than or equals 10", entity)
    }
    default -> {
        world.print("I don't care", @a)
    }
}

switch (let gamemode = player.getGamemode().valueOr(Gamemode.Survival)) {
    case Creative -> {
        player.setGamemode(Gamemode.Survival)
        world.showTitle(player, "Creative mode is not allowed!")
    }
    case Spectator -> {
        world.showActionbar(player, "You are in spectator mode.")
    }
}
```

## unless 语句

unless 语句判断给定的条件表达式是否为假，或给定的变量声明是否为空值，如果是则执行分支中的语句。分支必须离开 unless 语句所在的作用域（例如使用 `return`、`break` 或 `continue`），不能执行到作用域内的后续代码。

基本语法：

```text
unless (表达式或变量声明) 语句
```

与 if-let 不同的是，unless-let 的变量声明属于 unless 语句自身所在的作用域，而不是为假的分支所在的作用域。

示例：

```vanillang
unless(value >= 0) {
    return
}

unless(let player = Player.fromSelector(@p[name = "Steve"])) {
    return
}

let playerData = player.getData()
```

## while 语句

while 语句有两种写法：普通 while 语句和 while-let 语句。

while 语句可以拥有一个标签，用于指定 `break` 和 `continue` 的跳出点。标签是一种标识符，因此不能和作用域内的其他标识符重名。

### 普通 while 语句

基本语法：

```text
[label 标签] while (表达式) 语句
```

和大多数语言一样，while 语句用于在表达式为真时循环执行，需要注意条件表达式的类型必须是 `bool`。

示例：

```vanillang
while (player.getGamemode().valueOr(Gamemode.Survival) != Gamemode.Survival) {
    player.setGamemode(Gamemode.Survival)
}
```

### while-let 语句

基本语法：

```text
[label 标签] while (变量声明) 语句
```

while-let 语句用于解包一个可选类型的值，用法与 if-let 类似，在值非空时循环执行。

示例：

```vanillang
while (let player = Player.fromSelector(@r)) {
    world.kill(player)
}
```

## do-while 语句

do-while 语句在循环结尾判断条件，基本语法如下：

```text
[label 标签] do 语句 while (表达式)
```

do-while 语句可以拥有一个标签，用于指定 `break` 和 `continue` 的跳出点。标签是一种标识符，因此不能和作用域内的其他标识符重名。

示例：

```vanillang
do {
    world.print(count, @a)
    count += 1
} while (count <= 100)
```

## for 语句

for 语句是 while 语句的语法糖，用于循环遍历一个可迭代对象，基本语法如下：

```text
[label 标签] for (let 变量名 in 可迭代对象) 语句
```

可迭代对象是指实现了 `Iterable` 接口的对象。

for 语句可以拥有一个标签，用于指定 `break` 和 `continue` 的跳出点。标签是一种标识符，因此不能和作用域内的其他标识符重名。

示例：

```vanillang
for (let i in 0..9) {
    world.print(i)
}
```

## break 语句

用于跳出当前循环，如果有标签则跳出标签标注的循环，基本语法如下：

```text
break [标签]
```

示例：

```vanillang
break
break outer
```

注：如果 `break` 后面有换行符，则视为无标签，无论下一行是不是标识符。

## continue 语句

用于跳过本轮循环，如果有标签则跳过标签标注的本轮循环，基本语法如下：

```text
continue [标签]
```

示例：

```vanillang
continue
continue outer
```

注：如果 `continue` 后面有换行符，则视为无标签，无论下一行是不是标识符。

## return 语句

用于结束函数，可以返回一个值，基本语法如下：

```text
return [表达式]
```

示例：

```vanillang
return
return 0
```

注：如果 `return` 后面有换行符，则视为无返回值，无论下一行是不是表达式。

## reload 语句

用于重新加载数据包，用法：

```vanillang
reload
```

## 命令语句

用于编写原版指令，参考[内联命令块介绍](./command.md)

示例：

```vanillang
command {
    execute as @a[gamemode=creative] run gamemode survival
}
```

---

**附：Vanillang 语句文法产生式**

```ebnf
Statement ::= ExpressionStatement | AssignmentStatement | VariableDeclarationStatement | ConstantDeclarationStatement | BlockStatement | ControlFlowStatement | CommandStatement;

ExpressionStatement ::= ['try'] Expression;

AssignmentStatement ::= Expression AssignmentOperator ['try'] Expression;
AssignmentOperator ::= '=' | '??=' | '+=' | '-=' | '*=' | '/=' | '//=' | '%=' | '**=' | '&=' | '^=' | '|=' | '<<=' | '>>=' | '>>>=';

VariableDeclarationStatement ::= (LetPrimary '=' ['try'] Expression);

ConstantDeclarationStatement ::= ConstantDeclaration;

BlockStatement ::= [Metadata] '{' Statement* '}';

ControlFlowStatement ::= IfStatement | UnlessStatement | SwitchStatement | [ 'label' Identifier ] WhileStatement | [ 'label' Identifier ] ForStatement | ['label' Identifier] DoWhileStatement | ReturnStatement | BreakStatement | ContinueStatement | ReloadStatement;

CommandStatement ::= 'command' '{' Command* '}';

IfStatement ::= 'if' '(' (Expression | VariableDeclaration) ')' Statement [ 'else' Statement ];
UnlessStatement ::= 'unless' '(' (Expression | VariableDeclaration) ')' Statement;

SwitchStatement ::= 'switch' (ExpressionMatch | TypeMatch);
ExpressionMatch ::= '(' Expression ')' '{' ExpressionCase+ [DefaultCase] '}';
TypeMatch ::= '(' VariableDeclaration ')' '{' TypeCase+ [DefaultCase] '}';
ExpressionCase ::= 'case' Expression '->' Statement;
TypeCase ::= 'case' Type ['when' Expression] '->' Statement;
DefaultCase ::= 'default' '->' Statement;

WhileStatement ::= 'while' '(' (Expression | VariableDeclaration) ')' Statement;
DoWhileStatement ::= 'do' Statement 'while' '(' Expression ')';

ForStatement ::= 'for' '(' LetPrimary 'in' Expression ')' Statement;

ReturnStatement ::= 'return' [ Expression ];

BreakStatement ::= 'break' [ Identifier ];

ContinueStatement ::= 'continue' [ Identifier ];

ReloadStatement ::= 'reload';
```
