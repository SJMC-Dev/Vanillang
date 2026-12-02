# Vanillang 声明

Vanillang 支持多种声明，声明可以拥有元数据。
声明结尾使用换行符，无需使用分号。

## 导入声明

使用 `import` 关键字编写一个导入声明，后跟导入路径，基本语法如下：

```text
import 导入路径
```

导入声明有以下特性：

- 只能出现在模块最上方，不能位于其他声明的后面
- 具有公共前缀的导入路径可以使用花括号合并表示
- 花括号内可以使用 `self` 关键字来表示花括号前面的一个标识符
- `self` 只能位于花括号的首项
- 可以使用 `as` 关键字为导入的标识符指定别名，仅在当前模块生效
- 可以对一个模块使用 `*` 来导入这个模块下的所有标识符
- `as` 与 `*` 不能混用，`self` 与 `*` 也不能混用（指不能写 `self.*` 这种路径）

这些都是合法的导入声明：

```vanillang
import vanillang.types.*
import vanillang.world
import vanillang.entity.Entity
import foo.bar.{
    self as b,
    Baz,
    Qux as Q
}
import a.b.{
    c.d.{
        self as dd,
        *,
        e,
        F as Foo
    },
    g as h
}
```

## 变量声明

使用 `let` 关键字声明一个变量，基本语法如下：

```text
let 变量名 [: 类型注解] [= [try] 初始化表达式]
```

变量声明有以下特性：

- 可以位于模块顶层和函数体中
- 可以位于 `for`、`while`、`if` 和 `switch` 语句的括号中
- 除位于 `for` 语句的括号中时，其余情况必须包含初始化表达式
- 顶层变量的作用域是模块级的，其他变量声明的作用域是块级的
- 在表达式的类型可以推断时，类型注解可以省略
- 模块顶层的变量初始化仅在数据包加载时，`onLoad` 函数调用之前发生
- 函数内的局部变量初始化表达式可以使用 `try` 关键字简化错误传播

这些都是合法的变量声明：

```vanillang
let x: int = 1
let result = call(expr)
let value = try call(expr)

# for 语句括号内
let i in 0..9
```

注：

- 模块级变量的初始化在数据包加载时进行，它们在 `onLoad()` 执行前初始化
- 语言规范不保证模块级变量之间，及其与静态成员属性之间的初始化顺序

## 常量声明

使用 `const` 关键字声明一个编译时常量，本质是一个带有类型的字面量别名，基本语法如下：

```text
const 常量名 [: 类型注解] = 合法的常量表达式
```

常量声明有以下特性：

- 可以位于模块顶层和函数体中
- 不能位于控制流语句的括号中
- 类型只能为基本类型
- 必须包含合法的初始化表达式
- 类型注解可以省略

常量表达式的合法性判断按照以下规则进行：

- 一个数值类字面量是合法的初始化表达式
- 一个带有一元加减号的数值类字面量是合法的初始化表达式
- 一个类型匹配的编译时常量是一个合法的初始化表达式
- 一个非格式化的字符串字面量是合法的初始化表达式
- `true` 和 `false` 是合法的初始化表达式
- 数组或列表是合法初始化表达式，当且仅当它是空的，或每个元素都是一个合法初始化表达式
- 复合标签字面量是合法初始化表达式，当且仅当它是空的，或每个值都是一个合法初始化表达式

这些都是合法的常量声明：

```vanillang
const PI: float = 3.14
const MAX_PLAYERS_ONLINE = 10
const INITIAL_STATE = {mode: "survival"}
const NUM_ARRAY = [1, 2, 3, 4, -5]
```

## 函数声明

使用 `func` 关键字声明一个函数，基本语法如下：

```text
func 函数名[<泛型参数列表>]([参数: 参数类型注解]*) [-> 返回类型注解] [where 泛型约束] [函数体]
```

函数声明有以下特性：

- 可以位于模块顶层、结构体、类、接口、枚举和不透明类型中
- 位于类型上下文中时，也叫方法声明
- 返回值能被推断时，可以省略
- 支持默认值参数，必须位于非默认值参数之后
- 支持泛型参数与泛型约束
- 接口中的函数声明不能带有实现
- 实例方法带有隐含的 `this` 参数，用户无需也不能显式声明，编译器会为它分配第一个参数位
- 重写基类方法或实现接口方法后，该方法自动成为多态方法，子类或实现类型中需要显式使用 `override` 标注
- 作为成员方法时，可以单独为所在类型的泛型参数添加泛型约束
- 函数签名由函数名、泛型参数个数和参数列表唯一确定，生成签名时，泛型参数会被替换为位置占位符
- 函数声明支持重载，具有相同函数名、不同函数签名的函数可以共存

这些都是合法的函数声明：

```vanillang
func add(a: int, b: int) -> int { return a + b }
func setTime(time: int) -> void {
    command("26.3") {
        $time set $(time)
    }
}
```

注：

- 默认值参数的初始化仅在函数调用时未显式传入相应的实参的情况下进行
- 签名为 `onLoad()` 的模块顶层函数会在数据包加载后执行，该函数必须返回 `void`，它在所有模块级变量和静态成员初始化完成后执行
- 签名为 `onTick()` 的模块顶层函数会在每个游戏刻执行，该函数必须返回 `void`
- 上述两个函数可以在不同模块中声明多次，但语言规范不保证这些同名函数之间的执行顺序，实际应用中强烈建议一个数据包项目只声明单个 `onLoad()` 和 `onTick()`；库项目中不声明这两个函数

## 结构体声明

使用 `struct` 关键字声明一个结构体，基本语法如下：

```text
struct 结构体名[<泛型参数列表>] [implements 接口列表] [where 泛型约束] {成员声明}
```

结构体声明有以下特性：

- 只能位于模块顶层
- 支持泛型参数与泛型约束
- 不支持继承
- 可以实现任意多个接口
- 支持实例成员与静态成员，包括属性和方法
- 支持声明构造器和运算符重载
- 用户未显式声明构造器时，由编译器生成一个无参默认构造器
- 成员有 `public` 和 `private` 两种访问修饰符，访问修饰符应该始终位于成员声明的最前面
- 编译器不进行递归包含检查，带有不终止的递归包含时，数据包是非良构的

这些都是合法的结构体声明：

```vanillang
struct Complex {
    real: float
    imaginary: float

    init(real: float, imaginary: float) {
        this.real = real
        this.imaginary = imaginary
    }

    op +(other: Complex) -> Complex {
        return Complex(real + other.real, imaginary + other.imaginary)
    }
}

struct Foo {
    a: int = 0
    b: float = 0.0
}
```

## 类声明

使用 `class` 关键字声明一个类，基本语法如下：

```text
[final] class 类名[<泛型参数列表>] [extends 基类] [implements 接口列表] [where 泛型约束] {成员声明}
```

类声明有以下特性：

- 只能位于模块顶层
- 支持泛型参数与泛型约束
- 可以继承至多 1 个基类，不支持多继承
- 不能继承不透明类型
- 可以实现任意多个接口
- 使用 `final` 修饰的类不能被继承
- 支持实例成员与静态成员，包括属性和方法
- 支持声明构造器和运算符重载
- 用户未显式声明构造器时，由编译器生成一个无参默认构造器
- 成员有 `public`、`protected` 和 `private` 三种访问修饰符，访问修饰符应该始终位于成员声明的最前面

这些都是合法的类声明：

```vanillang
class Foo extends Bar implements Baz, Qux {
    private a: int = 0
    private b: float = 0.0

    func getA() -> int {
        return a
    }

    func getB() -> float {
        return b
    }

    func setA(a: int) -> void {
        this.a = a
    }

    func setB(b: float) -> void {
        this.b = b
    }
}

final class Box<T: type> where T notnone, T hasop ==(T) -> bool {
    value: T

    op ==(other: Box<T>) -> bool {
        return value == other.value
    }
}
```

## 接口声明

使用 `interface` 关键字声明一个接口，基本语法如下：

```text
interface 接口名[<泛型参数列表>] [where 泛型约束] {成员声明}
```

接口声明有以下特性：

- 只能位于模块顶层
- 支持泛型参数与泛型约束
- 不支持接口继承
- 成员只能是接口方法和运算符重载，必须是公有的，前面不能有访问修饰符
- 成员不能拥有实现
  
这些都是合法的接口声明：

```vanillang
interface Cloneable<T: type> {
    func clone() -> T
}

interface Stringable {
    func toString() -> string
}
```

## 枚举声明

使用 `enum` 声明一个枚举类型，基本语法如下：

```text
enum 枚举名[<泛型参数列表>] [implements 接口列表] [where 泛型约束] {成员声明}
```

枚举声明有以下特性：

- 只能位于模块顶层
- 支持泛型参数与泛型约束
- 不支持继承
- 可以实现一个或多个接口
- 支持声明枚举成员，它与所在的枚举存在事实上的继承关系，始终是公有的，前面不能有访问修饰符
- 支持声明实例方法、静态属性、静态方法和运算符重载
- 实例方法、静态属性和静态方法可以是 `public` 和 `private` 的，访问修饰符应该始终位于声明的最前面

这些都是合法的枚举声明：

```vanillang
enum Optional<T: type> {
    Some(value: T)
    None

    func hasValue() -> bool {
        return this instanceof Some
    }

    func valueOr(defaultValue: T) -> T {
        if (let value = this) {
            return value
        }

        return defaultValue
    }
}

enum Result<T: type, E: type> {
    Ok(value: T)
    Error(message: E)

    func isOk() -> bool {
        return this instanceof Ok
    }
}
```

## 枚举成员声明

使用以下基本语法在枚举声明中声明一个枚举成员：

```text
枚举成员名[(关联值: 类型注解)+]
```

枚举成员声明有以下特性：

- 只能位于枚举声明中
- 可以带有任意多个关联值，需要注明关联值的类型

这些都是合法的枚举成员声明：

```vanillang
Some(value: T)
None
```

## 不透明类型声明

使用 `opaque` 声明一个不透明类型，基本语法如下：

```text
opaque 类型名[<泛型参数列表>] [extends 基类] [implements 接口列表] [where 泛型约束] {成员声明}
```

不透明类型声明有以下特性：

- 只能位于模块顶层
- 只能位于标准库中
- 支持泛型参数与泛型约束
- 可以继承至多 1 个基类，不支持多继承
- 只能继承不透明类型
- 可以实现任意多个接口
- 支持实例方法和静态方法
- 不支持成员属性
- 支持声明运算符重载
- 不允许声明构造器
- 成员有 `public`、`protected` 和 `private` 三种访问修饰符，访问修饰符应该始终位于声明的最前面

这些都是合法的不透明类型声明：

```vanillang
opaque Entity {
}

opaque Player extends Entity {
}
```

## 类型别名声明

使用 `type` 关键字声明一个类型别名，基本语法如下：

```text
type 类型别名[<泛型参数列表>] [where 泛型约束] = 原类型注解
```

类型别名声明有以下特性：

- 只能位于模块顶层
- 支持泛型参数与泛型约束

这些都是合法的类型别名声明：

```vanillang
type NamespaceId = string
type Box<T: type> = T
```

## 成员属性声明

使用以下基本语法在结构体或类中声明一个成员属性：

```text
[static [const]] 属性名[: 类型注解] [= 初始化表达式]
```

成员属性声明有以下特性：

- 只能位于结构体声明、类声明和枚举声明（仅限静态属性）中
- 实例属性如果没有初始化表达式，则必须在构造器中使用赋值语句显式初始化；否则构造器中显式初始化的表达式视为初始化后的普通赋值
- 实例属性的初始化在基类初始化之前进行，声明中的初始化表达式在构造器调用之前按声明顺序求值
- 实例属性的初始化表达式中不能出现 `this` 和该类及其基类的实例成员
- 静态属性必须拥有初始化表达式，类型已知时可以省略类型注解
- 静态属性可以是常量，此时要使用 `const` 修饰，初始化表达式遵循常量表达式合法性规则
- 常量静态成员的类型和使用常量声明语法定义的常量一样，只能是基本类型

这些都是合法的成员属性声明：

```vanillang
id: int
name: string

static foo: Foo = Foo(expr)
static const MAX_ENTITIES = 20
```

注：

- 静态成员属性的初始化在数据包加载时进行，它们在 `onLoad()` 执行前初始化
- 语言规范不保证静态成员属性之间，及其与模块级变量之间的初始化顺序

## 运算符重载声明

使用关键字 `op` 声明一个运算符重载，基本语法如下：

```text
op 可重载运算符符号([参数: 参数类型注解]*) [-> 返回类型注解] [函数体]
```

运算符重载声明有以下特性：

- 可以位于结构体、类、接口、枚举和不透明类型中
- 返回值能被推断时，可以省略
- 不支持泛型参数与泛型约束
- 接口中的运算符重载声明不能带有实现
- 带有隐含的 `this` 参数，用户无需也不能显式声明，编译器会为它分配第一个参数位
- 重写基类运算符或实现接口运算符后，该运算符重载自动多态，子类或实现类型中需要显式使用 `override` 标注
- 运算符签名由运算符名和参数列表唯一确定
- 支持声明多个同名运算符重载，具有相同运算符名、不同签名的运算符重载可以共存

这些都是合法的运算符重载：

```vanillang
op +(other: Complex) -> Complex {
    return Complex(this.real + other.real, this.imaginary + other.imaginary)
}
```

## 构造器声明

使用 `init` 关键字声明一个构造器，基本语法如下：

```text
init([参数: 参数类型注解]*) 函数体
```

构造器声明有以下特性：

- 只能位于结构体和类中
- 没有返回类型
- 不支持泛型参数与泛型约束
- 带有隐含的 `this` 参数，用户无需也不能显式声明，编译器会为它分配第一个参数位
- 构造器签名由参数列表唯一确定
- 支持声明多个构造器，具有不同签名的构造器可以共存
- 无初始化表达式的实例成员属性和基类必须先后在构造器内显式初始化
- 在函数体中使用 `super` 关键字初始化基类，使用赋值语法初始化实例成员属性
- 必须先初始化所有实例成员属性后，才能初始化基类，因此以 `super(args)` 为分界，前后进行两阶段初始化；没有基类时不使用 `super(args)`，按所有属性都完成初始化的位置分界，每条分支独立判断分界
- 第一初始化阶段，该类的实例成员（含 `this` 显式访问和未遮蔽名字访问）只能作为被赋值的目标出现在 `=` 赋值语句的左边，单独的 `this` 和基类中的实例成员则完全不能出现
- 不含 `this` 和本类及其基类中的实例成员的语句在第一初始化阶段不受限制
- `super(args)` 只能位于函数体顶层，有基类时必须且只能出现一次
- `super(args)` 中不能使用本类及其基类的实例成员和 `this`
- 对声明中没有初始化表达式的成员属性进行第一次赋值视为初始化，其余情况视为普通赋值，第一次赋值指的是该语句的第一次实际执行
- 第一初始化阶段到达分界处时，每一条可能的执行路径上，所有没有初始化表达式的实例属性都必须至少被赋值一次。没有 `else` 的 `if` 和没有 `default` 的 `switch` 视为带有一个空分支
- 循环语句可能不执行，因此出现在循环语句中的类成员赋值不被视为保证执行的语句，循环语句在第一初始化阶段的出现不影响后续的赋值语句的初始化操作可能性判断
- 第一初始化阶段不能使用 `return` 和 `try`，但可以使用 `reload`
- 无参默认构造器等价于手写构造器 `init() {}` 或 `init() { super() }`，取决于是否有基类，默认构造器不能满足初始化规则时编译器报错

这些都是合法的构造器声明

```vanillang
# 有基类时适用
init(id: int, name: string) {
    this.id = id
    this.name = name
    alias = name
    super()
    world.print("Initialization successful")
}

# 没有基类时适用
init() {}
```

---

**附：Vanillang 声明文法产生式**

```ebnf
TopIdentifierDeclaration ::= [Metadata] ['private'] (VariableDeclaration | ConstantDeclaration | FunctionDeclaration | TypeDeclaration);

ImportDeclaration ::= 'import' ImportPath;
ImportPath ::= Identifier ('.' Identifier)* ['.' '*' | 'as' Identifier | '{' ImportPathList '}'];
ImportPathList ::= ImportPathItem (',' ImportPathItem)*;
ImportPathItem ::= 'self' ['as' Identifier] | ImportPath | '*';

VariableDeclaration ::= LetPrimary '=' Expression;
LetPrimary ::= 'let' Identifier [':' Type];

ConstantDeclaration ::= ConstPrimary '=' Expression;
ConstPrimary ::= 'const' Identifier [':' Type];

FunctionDeclaration ::= FunctionHeader [GenericConstraint] FunctionBody;
FunctionHeader ::= 'func' Identifier ['<' GenericParameterList '>'] '(' [ParameterList] ')' ['->' (Type | 'void')];
FunctionBody ::= '{' Statement* '}';
ParameterList ::= Parameter (',' Parameter)*;
Parameter ::= Identifier ':' Type ['=' Expression];

TypeDeclaration ::= StructDeclaration | ClassDeclaration | InterfaceDeclaration | EnumDeclaration | OpaqueDeclaration | TypeAliasDeclaration;

StructDeclaration ::= 'struct' Identifier ['<' GenericParameterList '>'] ['implements' Type (',' Type)*] [GenericConstraint] StructBody;
StructBody ::= '{' StructMember* '}';
StructMember ::= [Metadata] ['public' | 'private'] (Property | Method | Constructor | Operator);

ClassDeclaration ::= ['final'] 'class' Identifier ['<' GenericParameterList '>'] ['extends' Type] ['implements' Type (',' Type)*] [GenericConstraint] ClassBody;
ClassBody ::= '{' ClassMember* '}';
ClassMember ::= [Metadata] ['public' | 'protected' | 'private'] (Property | Method | Constructor | Operator);

Property ::= ['static' ['const']] Identifier [':' Type] ['=' Expression];
Method ::=  ['static' | 'override'] FunctionDeclaration;
Constructor ::= 'init' '(' [ParameterList] ')' FunctionBody;
Operator ::=  ['override'] OperatorOverloading;
OperatorOverloading ::= OperatorOverloadingHeader FunctionBody;
OperatorOverloadingHeader ::= 'op' OverloadableOperator '(' [ParameterList] ')' ['->' (Type | 'void')];

InterfaceDeclaration ::= 'interface' Identifier ['<' GenericParameterList '>'] [GenericConstraint] InterfaceBody;
InterfaceBody ::= '{' InterfaceMember* '}';
InterfaceMember ::= [Metadata] (FunctionHeader | OperatorOverloadingHeader);

EnumDeclaration ::= 'enum' Identifier ['<' GenericParameterList '>'] ['implements' Type (',' Type)*] [GenericConstraint] EnumBody;
EnumBody ::= '{' (EnumMember | EnumProperty | EnumMethod | EnumOperator)* '}';
EnumMember ::= [Metadata] Identifier ['(' EnumAssociatedValueList ')'];
EnumAssociatedValueList ::= EnumAssociatedValue (',' EnumAssociatedValue)*;
EnumAssociatedValue ::= Identifier ':' Type;
EnumProperty ::= [Metadata] ['public' | 'private'] 'static' ['const'] Identifier [':' Type] ['=' Expression];
EnumMethod ::= [Metadata] ['public' | 'private'] ['static' | 'override'] FunctionDeclaration;
EnumOperator ::= [Metadata] ['public' | 'private'] ['override'] OperatorOverloading;

OpaqueDeclaration ::= 'opaque' Identifier ['<' GenericParameterList '>'] ['extends' Type] ['implements' Type (',' Type)*] [GenericConstraint] OpaqueBody;
OpaqueBody ::= '{' OpaqueMember* '}';
OpaqueMember ::= [Metadata] ['public' | 'protected' | 'private'] (OpaqueMethod | OpaqueOperator);
OpaqueMethod ::= ['static' | 'override'] FunctionDeclaration;
OpaqueOperator ::= ['override'] OperatorOverloading;

TypeAliasDeclaration ::= 'type' Identifier ['<' GenericParameterList '>'] [GenericConstraint] '=' Type;
```