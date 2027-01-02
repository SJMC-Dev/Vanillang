# Vanillang 保留字及远期计划

这些词在 Vanillang 中保留给未来使用：

| 保留字           | 描述                                                                                                |
| ---------------- | --------------------------------------------------------------------------------------------------- |
| `namespace`      | 当前命名空间，它始终等于构建的项目名，用于命名空间字面量，也可以作为一个编译时字符串常量            |
| `package`        | 在导入语法中表示当前模块所属的根包，只能位于导入路径的开头                                          |
| `ok`             | 上下文关键字，在表达式中表示 `Status<E>.Ok`，`E` 的类型取决于上下文                                 |
| `error`          | 上下文关键字，在表达式中表示 `Result<T, E>.Error` 或 `Status<E>.Error`，`T`、`E` 的类型取决于上下文 |
| `out`            | 用于声明一个协变的泛型类型参数                                                                      |
| `in`             | 用于声明一个逆变的泛型类型参数                                                                      |
| `generic`        | 用于声明一个泛型泛型参数                                                                            |
| `async`、`await` | 用于异步控制，`onLoad`、`onTick` 和 `onBuild` 不能是 `async` 的                                     |
| `yield`、`from`  | 生成器语法，`yield` 也用于控制流块表达式产出值，`from` 配合调用语法也用于从 `MetaInfo` 构造语言元素 |
| `decorate`       | 用于调用装饰器                                                                                      |
| `record`         | 纯数据类型，是 `struct` 的语法糖，默认构造器的参数按成员声明顺序排列，构造时依次赋值给成员          |
| `assert`         | 用于断言检查，前面带有 `static` 时强制编译期断言，否则阶段取决于上下文                              |
| `typeof`         | 获取一个表达式的类型，可以位于任意需要类型的上下文中，包括表达式中的类型，内部的表达式不会被求值    |
| `typename`       | 返回一个类型的限定名字符串                                                                          |
| `guide`          | 上下文关键字，用于定义泛型类型的实参推导指引                                                        |
| `defer`          | 用于修饰一个在当前块级作用域结束时执行的语句                                                        |
| `meta`           | 用于声明一个元函数，也就是编译期执行的函数                                                          |
| `macro`          | 原计划用于声明一个 AST 宏，现暂时不打算加入该特性                                                   |
| `where`          | 表示泛型约束的开始                                                                                  |
| `when`           | 表示泛型特化的开始                                                                                  |
| `countof`        | 用于获取一个参数包的参数个数                                                                        |
| `requires`       | 用于表示一个基于语法与语义合法性的泛型约束常量表达式，类型为 `Concept`                              |
| `sats`           | 显式将 `bool` 编译期常量表达式转换为 `Concept`                                                      |
| `enhance`        | 上下文关键字，为 `requires` 表达式提供语句合法前提下值为真的额外条件                                |
| `is`             | 判断两个类型或泛型是否相同，返回 `Concept`                                                          |
| `shad`           | 用于声明一个资源包着色器函数，`shader` 计划作为标准库的一个模块名，所以用 `shad`                    |
| `uniform`        | 用于声明一个跨调用一致的变量，只能在着色器中使用                                                    |
| `comp`           | 用于声明一个编译期执行的 GPU 函数，核函数不设专门的函数类别，由标准库实现                           |
| `get`、`set`     | 上下文关键字，用于声明访问器                                                                        |
| `mixin`          | 上下文关键字，用于声明一个 Mixin                                                                    |
| `with`           | 上下文关键字，用于引入一个 Mixin                                                                    |
| `metainfo`       | 用于静态反射，获取一个类型为 `MetaInfo` 的常量表达式，该类型位于标准库模块 `vanillang.reflect`      |
| `runtimeinfo`    | 用于动态反射，获取一个类型为 `RuntimeInfo` 的值，该类型位于标准库模块 `vanillang.reflect`           |
| `!`              | 非空断言运算符，用于获取 `Optional<T>` 包装的对象，如果对象为 `none` 则禁用数据包，该符号不跨行解析 |
| `...`            | 泛型参数或函数参数包与解包语法                                                                      |

## 已有计划简要清单

### 简化错误处理的表达式关键字

可以直接使用上下文关键字 `ok` 表示 `Status<E>.Ok`，`error(e)` 表示 `Result<T, E>.Error` 或 `Status<E>.Error`：

```vanillang
func process() -> Status<string> {
    let success = doSomething()
    if (!success) return error("Process failed")
    return ok
}
```

这两个关键字都只在表达式中，且作为标识符进行名字查找失败时生效。

### final 属性与方法

可以使用 `final` 修饰实例属性与实例方法，修饰实例属性时表示不能被重新赋值，修饰实例方法时表示不能被重写。

### 默认值参数的关键字传参和省略类型注解

含有默认值的参数可以使用关键字传参以便跳过部分直接使用默认值的参数，该语法不适用于函数类型的值和可调用的匿名类型对象：

```vanillang
world.print(msg, target: @r)
```

声明默认值参数时，可以省略类型注解，靠类型推断来得到参数类型，推断失败时报错：

```vanillang
func print(value: string, target = @a) -> void {
    command { $tellraw $(target) $(value) }
}
```

位于参数包之后的默认值参数只能通过关键字传参来改变实参的值，在可调用匿名类型对象中，这样的值无法在调用时改变。

### 基本类型的内建方法语法糖

标准库可以使用 `metadata[method]` 标注一个第一个参数为基本类型的函数，标注后对基本类型使用方法语法，相当于直接把值作为第一个参数调用函数，同时不影响函数原本的用法。
使用方法语法调用这些函数时，第一个参数按 `this` 的语义处理。

### 文档注释

以 `#**` 开头的注释会被视为文档注释，和多行注释一样以 `*#` 结尾，文档注释除首行外，每行应该以 `*` 开头，后面的内容视为 Markdown 文本。

### 多行字符串

以 `'''` 或 `"""` 包围的字符串是多行字符串，前面可以用 `f` 或 `r` 表示格式化的或原始的，它们支持代码内换行，开始标记后面必须有换行，该换行不属于字符串的值，这样每一行的第一个非空字符都属于该字符串内部，编译器会移除每一行开头空格的最长公共前缀，结束标记前只有空格时，这些空格及其前面的换行不属于字符串的值；空白行不参与公共前缀的计算：

```vanillang
func makeText() {
    let text = """
        Line 1
        Line 2
        Line 3
    """

    return text
}
```

插值表达式位于最开头时，不计其中可能出现的空格：


```vanillang
func makeFormattedText(value: string) {
    let text = f"""
        Begin
        $(value)
        End
    """
}
```

### 值泛型参数、泛型变量、泛型约束与泛型特化

远期支持编译时的值泛型参数，可以使用以下语法声明：

```text
参数名: 类型注解
```

其中类型注解只能是 `int`、`float`、`long`、`double`、`string` 和 `bool`

特化泛型与主泛型共享相同的泛型约束，因此不再使用 `where`，用 `when` 关键字可以进行特化，比如：

```vanillang
struct Factorial<N: int> {
    static value: int = N * Factorial<N - 1>.value
}

struct Factorial<N: int>
    when Concept(N == 0) {
    static value: int = 1
}
```

其中，泛型约束和特化条件表达式的类型必须是 `Concept`，该类型在标准库模块 `vanillang.concept` 中，提供运算符 `&` 和 `|` 的重载，以及到 `bool` 的类型转换运算符重载。
`Concept` 到 `bool` 的转换是 `implicit` 的；反过来，`bool` 不能隐式转换到 `Concept`，需要时写显式构造：

```vanillang
# 此处仅作示意，省略大多数实现细节
struct Concept {
    private value: bool

    meta init(value: this) {}

    metadata[implicit]
    meta op(bool(this)) { return value }
}
```

直接显式构造可能略显麻烦，所以也可以使用 `sats` 关键字来把 `bool` 转换成 `Concept`：

```vanillang
struct Factorial<N: int> when sats(N == 0) {
    static value: int = 1
}
```

计划支持为 `let` 和 `const` 提供泛型参数，带来更强大的泛型系统。
计划加入 `extends` 和 `super` 运算符，它们都返回 `Concept`，用来检查继承和接口实现关系，需要注意的是它们都只是普通的表达式，不能检查函数体。
计划加入 `requires` 表达式，它的类型是 `Concept`，用于合法性检查，参考以下用例：

```vanillang
const addable<T: type> = requires(a: T, b: T) { a + b }

func add<T: type>(a: T, b: T) -> T
    where addable<T> {
    return a + b
}
```

同样地，静态成员属性也可以是泛型的。但实例成员属性和局部变量不能是泛型的。

`requires` 表达式作为函数调用的最后一个参数时，可以尾随，语法类似于函数表达式：

```vanillang
const myConcept<T: type>: Concept = call(arg) {
    requires(x: T)
    x[0] = 1
}
```

约束与特化子句的最外层不解析尾随函数表达式，防止歧义。

对于只有单个表达式的简单合法性检查，可以使用 `requires(expr)` 简写：

```vanillang
const defaultConstructable<T> = requires(T())
```

对于带有大括号体的声明，泛型约束和特化子句始终在大括号开始之前最后解析；对于带有等号的声明，泛型约束和特化子句始终在整个声明的最后解析。

当 `requires` 表达式合法时，可以使用 `enhance` 关键字增强它的值为真的条件，该关键字仅在 `requires` 表达式中解析。`enhance` 表达式会求值：

```vanillang
const sameCloneableReferenceType<T, U> = requires(x: T, y: U) {
    x === x
    y === y
    x.clone()
    y.clone()
    enhance T is U
}
```

`enhance` 也可以写在简写 `requires` 内部的表达式之前：

```vanillang
const sameType<T, U> = requires(enhance T is U)
```

泛型实参确定后首先检查约束。约束不满足，或函数体以外的待决部分替换失败时，泛型函数不参与重载决议，而不是报硬错误，但返回类型推断失败时仍然是硬错误。约束与特化子句中，待决的部分只能出现在 `requires` 表达式内，对不在 `requires` 表达式内的所有名字会递归检查待决性。

可以把一个类型为 `Concept` 且能合法接收单个泛型参数的编译时常量泛型直接放在泛型类别位置，为整个泛型约束增加一个合取项，它的泛型类别就是接收者的类别，它不适用于特化，特化声明中相同泛型参数的类别和声明处约束必须与主泛型保持一致。用于泛型参数包时，对包中每个元素分别约束，增加的合取项为 `(约束名<参数包名> & ...)`，空包视为满足：

```vanillang
const addable<T> = requires(a: T, b: T) { a + b }
const stringable<T> = requires(a: T) { string(a) }

func add<T: addable>(a: T, b: T) {
    return a + b
}

func printAll<Ts: stringable...>(values: Ts..., target = @a) { ... }
```

类似地，具名约束也可以作用于函数参数，表示它的类型是一个受到该约束的匿名泛型参数：

```vanillang
func save(data: serializable) {
    storage.write(data.serialize())
}
```

类型或泛型类别处的具名简单约束计入函数签名，可用于重载决议。

约束还可以放在允许自动类型推断的上下文中，比如函数返回值类型、默认值参数、泛型默认值参数或变量的类型注解，约束不参与反向类型推导：

```vanillang
let x: numeric = 1
let data: serializable = PlayerData()
const resource: resourceId = `minecraft:stone`

func add(a: numeric, b: numeric) -> numeric {
    return a + b
}

func loadData(path: string) -> serializable {
    return PlayerData.load(path)
}

func makeAdder(offset: numeric) -> callable {
    return func(x) {
        return x + offset
    }
}

# 推断失败
# let x: numeric = none
# let x: numeric = data["value"]
# typeof(data) is dict
```

开放值泛型参数后，泛型实参最外层不解析位移运算及更低优先级的运算符，需要时加括号，此时完整的解析规则是：

- 先尝试解析泛型参数列表，其中 `>>` 和 `>>>` 可以拆分为多个 `>`，解析失败则回退
- 最外层的 `>` 由拆分得到且拆分后仍有剩余时，回退
- 否则，满足以下任一条件时视为泛型参数，都不满足则回退：
    - 尖括号内的最外层没有逗号和冒号，或当前位置不允许它们作为分隔符
    - 实参中含有只能是类型的写法
    - `>` 后面的 token 在表达式中可以位于一个标识符的后面
    - `>` 后面的 token 不能作为表达式的开头
- 回退指回到 `<` 的位置，按照小于运算符解析

当运算符的前缀与后缀解释均存在可能，且其后在同一行内可以构成合法的前缀运算数时，优先采用前缀解释。

所有泛型，包括类型别名，均可拥有特化，特化必须与主泛型在同一作用域：

```vanillang
type Conditional<B: bool, T, F> = F
type Conditional<B: bool, T, F> = T when sats(B)

type Store<T> = CommandStore<T>
type Store<T> = EntityStore<T> when T extends Entity
```

函数特化不参与重载决议，它在重载决议之后进行。
含有约束或特化的类型别名不具备透明属性，不能参与类型推断，为了防止修改代码导致类型别名的透明性被破坏，可以标注元数据 `metadata[transparent]`，编译器会在别名不透明时报错。

### 泛型构造器与运算符重载

计划支持为构造器和运算符重载提供泛型参数，带来更强大更灵活的语言内扩展能力。
构造器与运算符重载的泛型实参只能自动推导，不能手动指定。

### 引用类型的泛型型变

在泛型参数声明中可以使用 `out` 和 `in` 表示协变和逆变的类型参数，只对 `class`、`interface` 和 `opaque` 开放型变，且含有型变参数的声明不支持手动继承和特化：

```vanillang
class Producer<T: out> where requires() { T() } {
    func produce() -> T {
        return T()
    }
}

class Consumer<T: in> {
    func consume(x: T) -> void {
        doSomething(x)
    }
}
```

型变仅在泛型实参是引用类型时发生，值类型仍然是不变的。
`T?` 和 `Result<T, E>` 在 `T` 协变时是协变的。
非私有、非 `final` 的实例属性只能是不变的。`get` 访问器可以是协变的，`set` 访问器可以是逆变的。
非 `this` 的协变属性只能读，逆变属性只能写。
`final` 属性只能是不变或协变的。
协变类型不能作为参数（构造器除外），逆变类型不能作为返回值。
同一个型变接口对同一类型或同一继承体系最多只能实现一次。
泛型类型推断不考虑型变。

### 参数包、解包语法及折叠表达式

在泛型参数中使用 `参数名: 参数类别...` 的形式显式声明一个泛型参数包，它只能作为最后一个非默认值泛型参数声明，其中参数类别为 `type` 时可以省略不写。
在函数参数中使用 `参数名: 类型名...` 的形式声明一个函数参数包，类型名可以省略不写，此时由编译器隐式声明一个只能靠推断实例化的匿名不变泛型类型参数包。

函数参数声明的顺序规则如下：

- 参数包前面，非默认值参数在前，默认值参数在后
- 参数包后面只能有默认值参数和最多一个非默认值参数，该非默认值参数如果存在则只能作为最后一个参数，只能通过尾随函数表达式语法传入；不存在时，尾随函数表达式可以匹配到参数包

参考语法：

```vanillang
func accumulate<T: type...>(x: T...) {
    return (x + ...)
}

# 等价写法
# func accumulate<T...>(x: T...)
# func accumulate(x...) # 不能显式指定类型实参

# 函数参数包也可以指定具体类型，它参与泛型实例化，但元素在实例化之前参与类型检查
func intAccumulate(x: int...) {
    return (x + ...)
}
```

泛型参数中也可以使用值泛型参数包，此时不能显式指定泛型类型参数包：

```vanillang
func genericIntAccumulate<N: int...>() {
    return (N + ...)
}

func genericIntAccumulate<N: int...>(x: int...) {
    return (N + ...) + (x + ...)
}
```

对参数包使用下标语法可以获取第 `i` 个元素，得到一个表达式或类型注解或表达式中的类型前缀（例如在构造语法中）：

```vanillang
func accum<N: int...>() {
    let res = 0
    for (const i in 0..(countof(N) - 1)) {
        res += N[i]
    }
    return res
}
```

解包语法是在包或含有包的表达式后跟 `...` 的写法，它生成一个逗号分隔的表达式或类型注解列表：

```vanillang
func someFunc(x...) {
    doSomething(preprocess(x)...)
}
```

折叠表达式是针对可结合运算中含有包的情况下的简写，分为一元左折叠，一元右折叠，二元左折叠，二元右折叠：

```vanillang
(... + x) # 一元左折叠
(x - ...) # 一元右折叠
(1 * ... * x) # 二元左折叠
(x / ... / 1) # 二元右折叠
```

包也可以换成含有包的表达式：

```vanillang
(... + foo(x))
(foo(x) - ...)
(1 * ... * foo(x))
(foo(x) / ... / 1)
```

在解构语法中，可以手动引入一个参数包：

```vanillang
func save<T>(data: T) -> void {
    const names = reflect.memberNames<T>()
    let (fields...) = data
    for (const i in 0..(countof(fields) - 1)) {
        let name: string? = names[i]
        writeField(name!, fields[i])
    }
}
```

### 构造器赋值语法糖

使用 `: this` 定义一个调用时立即赋值给同名且无初始化器的实例属性的构造器参数：

```vanillang
struct Vec3<T> {
    x: T
    y: T
    z: T

    func init(x: this, y: this, z: this) {}
    #*
        等价于
        func init(x: T, y: T, z: T) {
            this.x = x
            this.y = y
            this.z = z
        }
    *#
}
```

### 泛型类型的实参推导指引

在泛型类型声明中可以使用 `guide this` 定义一个实参推导指引：

```vanillang
struct Vec3<T> {
    x: T
    y: T
    z: T
    
    func init(x: this, y: this, z: this) {}
    func init() {
        x = 0
        y = 0
        z = 0
    }

    guide this() -> Vec3<int>
}

let v1 = Vec3() # Vec3<int>，类型实参匹配失败，推断失败，但指引可用
let v2 = Vec3(1.0, 2.0, 3.0) # Vec3<float>，类型实参匹配失败，但推断可用
let v3 = Vec3<bool>(true, true, false) # Vec3<bool>，类型实参匹配成功
```

指引可以声明自己的泛型参数，构造时优先匹配类型的泛型参数，匹配失败时尝试基于构造器的泛型类型推断，推断失败则尝试匹配指引的泛型参数。
指引具有自己的作用域，根据内层作用域优先的原则，它会遮蔽类型的同名泛型参数：

```vanillang
struct Array<T, N: int> {
    func init(values: T...) {}

    guide this<T, Rest...>(T, Rest...) -> Array<T, countof(Rest) + 1>
}
```

注意：使用构造器参数推断泛型参数成功，但显式指定的泛型参数中含有推断过程中未使用的参数时，视为推断失败。

### 枚举成员与 record 的解构语法

在变量声明处可以对 `record` 使用解构语法，括号前面不写类型名：

```vanillang
record Vec3<T> where numeric<T> {
    x: T
    y: T
    z: T
}

record Vec2<T> where numeric<T> {
    x: T
    z: T
}

let (x, y, z) = someFunc() # returns a Vec3<int>
```

在 `instanceof` 和 `switch-let` 类型匹配中，可以直接对枚举成员或 `record` 使用解构语法：

```vanillang
func proc() {
    switch (let r = getResult()) {
        case Ok(value) -> {
            world.print(value)
        }
        case Error(message) -> {
            world.print(f"error: $(message)")
        }
    }
}

func norm<C: generic>(vec: C<float>) -> float {
    switch (let v = vec) {
        case Vec3<float>(x, y, z) -> {
            return (x ** 2 + y ** 2 + z ** 2) ** 0.5
        }
        case Vec2<float>(x, z) -> {
            return (x ** 2 + z ** 2) ** 0.5
        }
        default -> {
            return 0
        }
    }
}
```

### 元函数与编译期计算

通过使用关键字 `meta` 来声明元函数，表示函数的执行是在编译期完成的，特性如下：

- 不能调用普通函数
- 不支持内联命令块语句，支持内联命令块表达式
- 使用 `metadata[primitive(<等级>)]` 标注的元函数是编译期原语，它只能使用函数体占位符，其中等级会影响到对原语调用的合法性检查
- `const` 声明的变量在元函数中可计算
- 普通函数调用时只接收常量表达式

未来会将常量表达式放宽到任意值类型，并定义合法性检查。其中，元函数的返回值在类型满足常量表达式合法性的必要条件，且调用没有实参或实参全为常量表达式时是常量表达式。

签名为 `onBuild()` 的元函数会在构建时自动执行，它必须返回 `void`。

通过使用关键字 `comp` 来声明编译期并行计算函数，它默认会在 GPU 上运行，标准库会提供 `Invocation` 类型，当函数的第一个参数为 `Invocation` 类型时，它可以作为核函数在编译期启动。

### 异步 for、编译期 for 与参数包 for

`AsyncIterable<T>` 表示一个可以异步迭代的对象，相应的迭代器是 `AsyncIterator<T>`，使用 `for-await` 进行异步迭代：

```vanillang
async func iter<T>(x: AsyncIterable<T>) {
    for (await let i in x) {
        doSomething(i)
    }
}
```

被迭代对象是一个编译期常量或值泛型参数包时，可以使用 `for-const` 来实现常量迭代，编译期直接内联展开：

```vanillang
func acc() {
    let res = 0
    for (const i in 1..100) {
        res += i
    }
    return res
}
```

`for-const` 中不允许使用作用于该循环的 `break` 和 `continue`，无论是在语句还是在表达式中。

函数参数包也可以迭代：

```vanillang
func printEach(x..., target = @a) {
    for (let i in x) {
        world.print(i, target)
    }
}
```

### 函数表达式与尾随语法

基本语法如下：

```text
func(参数列表) [-> 返回值] { 函数体 } # 表示运行时函数
meta(参数列表) [-> 返回值] { 函数体 } # 表示编译时函数
shad(参数列表) [-> 返回值] { 函数体 } # 表示着色器函数
comp(参数列表) [-> 返回值] { 函数体 } # 表示编译期 GPU 函数
```

用法示例：

```vanillang
let add = func(a, b) -> typeof(a + b) { return a + b }
```

支持尾随语法，仅在函数调用表达式后面使用，如果尾随函数是唯一参数，那么调用表达式括号可省略。


```text
{ 
    [func | meta | shad | comp](参数列表) [-> 返回值]
    函数体
}
```

示例：

```vanillang
addCallback {
    func() -> void
    doSomething()
}

map(a) {
    meta(a) -> a
    return doSomething(a)
}

pack {
    func(a, b)
    return makeBox(a, b)
}
```

支持使用元数据 `autometa` 标注一个非 `meta` 的函数，编译器会自动生成同签名的 `meta` 并进行语义检查，它等价于手写一份函数体完全相同的 `meta`：

```vanillang
metadata[autometa]
func clamp(x: int, lo: int, hi: int) -> int {
    return x < lo ? lo : (x > hi ? hi : x)
}

const a = clamp(15, 0, 10)    # 实参是常量，选中生成的 meta
let b = clamp(score, 0, 10)   # 运行时调用 func
```

反过来，也可以使用 `autofunc` 标注一个非 `func` 的函数：

```vanillang
metadata[autofunc]
meta max(x: int, y: int) -> int {
    return x >= y ? x : y
}
```

`autoshad` 和 `autocomp` 同理。自动生成的同签名函数不会造成命名冲突，它们都会成为重载集中的一部分。
这种自动生成在泛型实例化之前完成，与被标注的函数签名同阶段的参数中的函数类型的执行阶段会同步变化，返回值的函数类型不会。

尾随语法配合参数包、标准库定义的类型化执行上下文和编译期计算，就构成了 Vanillang 的执行上下文语法：

```vanillang
execute.with(As(@a), At(@s), Align("xyz")) {
    func() -> void
    doSomething()
}
```

### 简化的泛型函数与泛型函数表达式

计划支持省略参数列表中的非默认值参数类型注解，每省略一个类型注解，编译器就会自动新增一个隐含的泛型参数，在函数签名中，它们位于所有泛型参数之后，调用时只能自动推导，不能手动指定：

```vanillang
func add(a, b) {
    return a + b
}

# 类型推断成功时等价于调用
func add<T: type, U: type>(a: T, b: U) {
    return a + b
}
```

参数类型注解是约束时，同样会新增一个隐含的泛型参数，规则与省略类型注解时相同，并额外受到该约束。

对于省略参数类型的函数表达式，编译器会优先尝试进行类型推断，若所有参数类型均推断成功，则该函数表达式的类型为函数类型，否则它是一个具有调用运算符的泛型重载的值类型对象，编译器会为它生成一个模块级的匿名类型，它有内部名字，但不能在源代码中使用。该规则也适用于将泛型函数名用于赋值或传参。生成的匿名类型位置始终取决于函数声明或表达式所在的模块，与在哪里被调用无关。

同样地，可以显式编写一个泛型函数表达式或其尾随形式：

```vanillang
let add = func<T: type>(a: T, b: T) where addable<T> {
    return a + b
}

callback {
    func<T: type>(value: T)
    doSomething(value)
}
```

### 访问器语法

实例属性的类型注解位置如果写的是 `get` 或 `set`，且后面跟随大括号，则该位置不再是类型注解，该实例属性也不再是真实的属性，它是一个访问器，可以像实例属性一样使用，但实际上是实例方法的语法糖。可以通过尾随函数表达式的语法指定访问器的行为，但它和普通的函数表达式不同，它有隐含的 `this`，属于特殊语法：

```vanillang
struct Interval {
    ticks: int
    seconds: get {
        func() -> int
        return ticks // 20
    }
    seconds: set {
        func(value: int) -> void
        ticks = value * 20
    }
    redstoneTicks: get {
        func() -> int
        return ticks // 2
    }
}
```

`get` 访问器不能是泛型的，它必须指定非 `void` 的返回类型，不能拥有参数。
`set` 访问器可以是泛型的，还可以拥有重载，它必须返回 `void`，只有单个参数，它的泛型实参不能手动指定，只能推导。

### 装饰器

是一个普通函数或元函数，用于装饰声明，其中类型声明只能使用元函数装饰，要求第一个参数始终是 `MetaInfo`，函数声明和变量声明可以使用普通函数装饰。

示例：

```vanillang
func debugOutput(f: func() -> void, msg: string) -> func() -> void {
    world.print(msg)
    return f
}

decorate[debugOutput("Calling")]
func foo() {
    doSomething()
}

meta withId(info: MetaInfo) -> MetaInfo {
    return info.addProperty("id", metainfo(int))
}

decorate[withId]
struct Quest {
    title: string
}
```

### 反引号字面量

见下表：

| 字面量      | 语法                     | 类型          | 含义                             |
| ----------- | ------------------------ | ------------- | -------------------------------- |
| 命名空间 ID | \`<命名空间>:<路径>\`    | `NamespaceId` | 表示一个原版命名空间 ID          |
| 标签        | \`#<命名空间>:<标签名>\` | `Tag`         | 表示一个原版标签                 |
| 三维坐标    | \`<x\> <y\> <z\>\`       | `Position3`   | 表示一个原版指令中的三维坐标格式 |
| 二维坐标    | \`<x\> <z\>\`            | `Position2`   | 表示一个原版指令中的二维坐标格式 |

注：

- 命名空间写 `namespace` 时，表示当前构建的命名空间名，不是 'namespace' 这个字面名字

反引号字面量也可以是格式化的：

```vanillang
let blockName = "stone"
let namespaceId = f`minecraft:$(blockName)`
```

### 控制流表达式

在表达式上下文中使用 `if`、`switch`、`while`、`do-while` 和 `for`，返回特定的值，具体参考下表：

| 控制流                       | 返回值类型                                     |
| ---------------------------- | ---------------------------------------------- |
| `if` 无 `else`               | `T?`                                           |
| `if` 有 `else`               | `T`，两个分支类型相同                          |
| `for`、`while` 和 `do-while` | `Vector<T>`，`for-const` 为 `Array<T, N: int>` |
| `switch` 覆盖全部情况        | `T`                                            |
| `switch` 未覆盖全部情况      | `T?`                                           |

语法类似于语句，但分支体不再是语句，而是普通表达式或控制流专用的块表达式。其中，块表达式可以执行语句，块可以在结束时使用一个单一的表达式语句表示值，也可以使用 `yield` 在任意位置结束块并产出值，块里面不能直接写 `return` 和 `try`，在控制流表达式中 `yield` 也不再是生成器语法。

具体参考以下写法：

```vanillang
let myDialog = Dialog("Menu", DialogPage(
    for (let place in places) DialogButton(place.name) {
        func() -> void
        world.teleport(player, place.position)
    },
    if (player.isAdmin()) DialogButton("Admin") {
        func() -> void
        openAdmin(player)
    },
    if (let guild = myGame.getGuild(player)) {
        if (guild.hasCustomizedName()) {
            yield DialogText(f"Joined guild: $(guild.getCustomizedName())")
        }
        DialogText(f"Joined guild: $(Guild.getDefaultName())")
    } else DialogText("No joined guild")
))

myDialog.show(player)
```

注：

- 在语句上下文中，控制流始终优先解析为语句，仅在表达式上下文中解析为表达式
- 循环表达式不支持使用标签，但块中可以使用 `break` 和 `continue`
- 分支以 `{` 开头时，优先解析成块而不是复合标签字面量，需要解析成复合标签字面量时加括号

### 开放不透明类型的继承与不透明类型的成员属性和构造器

目前不透明类型只能由标准库定义，未来会开放自定义不透明类型，前提是它从标准库中继承。

此外，计划支持不透明类型的成员属性，所有不透明类型都应该支持静态属性，部分不透明类型支持实例属性，它的语义由语言规范单独定义。例如，`Entity` 及其子类型的实例属性默认位于实体 NBT 的 `data` 字段中，但可能被优化到记分板：

```vanillang
opaque Golem extends Entity {
    bonus: int?

    func init(bonus: this, x: float, y: float, z: float) {
        super(`minecraft:zombie`, x, y, z)
    }
}
```

其中，不透明类型的构造器可以让构造语法用于创建原生对象，但语言仍然不管理它的生命周期，因此不支持直接或间接包含引用类型。
由于有悬空的可能，不透明类型的实例属性类型只能是 `T?`。
和类的两阶段初始化不同，不透明类型的构造器必须先调用 `super` 再执行其他操作，`: this` 语法糖对应的赋值语句移到 `super` 之后。

`final` 关键字也将会支持修饰不透明类型，用于禁止继承某些特殊的类型，比如 `Player`。

### 常量解包与常量匹配

计划加入 `if-const`、`unless-const` 解包和 `switch-const` 匹配，在泛型代码中，实例化时不满足的分支会被直接丢弃，不会报错：

```vanillang
func parseColor<S: string>() -> int {
    return switch (const result = color.parse(S)) {
        case Ok(value) -> value
        case Error(message) -> {
            static assert(false, message)
            yield 0
        }
    }
}

func showHud() {
    if (const hud = shader.support()) {
        showShaderHud(player, hud.gameVersion)
    } else {
        showBossbarHud(player)
    }
}
```

对于 `unless-const`，泛型实例化过程中如果解包常量为空值则丢弃 unless 语句所在作用域中的后续语句，否则丢弃自身的分支：

```vanillang
meta makeValue<T>() -> T? {
    return someMetaFunction<T>()
}

func testValue<T>() -> bool {
    unless (const value = makeValue<T>()) {
        return false
    }

    return true
}
```

`switch-let` 中实例化后不可能匹配到的分支也是如此：

```vanillang
func printArgument(value: stringable) {
    switch (let v = value) {
        case string -> world.print(v)
        default -> world.print(f"$(v)")
    }
}
```

`if` 语句和表达式也类似，条件表达式是编译期常量时，泛型实例化过程中不满足的分支会被直接丢弃。
`unless` 语句的条件表达式是编译期常量时，泛型实例化过程中同样会丢弃自身的分支或所在作用域中的后续语句。

### 泛型泛型参数

`: generic` 表示泛型泛型参数，泛型泛型参数只能是泛型类型：

```vanillang
# 容器由调用方决定
func collect<C: generic, T>(items: Iterable<T>) -> C<T>
    where requires(result: C<T>, item: T) { result.append(item) } {
    let result = C<T>()
    for (let item in items) { result.append(item) }
    return result
}

let names = collect<Vector>(source)
```

泛型泛型参数视为泛型类别的非待决名，在表达式中参与合法性检查，例如 `is` 表达式。
注意：`extends` 和 `super` 属于具体的类型关系，泛型不存在继承关系。

函数本身就不支持作为泛型参数，因此泛型泛型参数也不接收泛型函数；同理，值泛型参数只能是基本类型中的一部分，泛型变量的类型又不一定在实例化之前已知，所以泛型泛型参数也不接收泛型变量。
约束运算可以使用元函数来实现：

```vanillang
meta allOf(concept: Concept...) {
    return (concept & ...)
}

meta anyOf(concept: Concept...) {
    return (concept | ...)
}

func printAll<Ts...>(values: Ts..., target = @a)
    where allOf(stringable<Ts>...) {
    for (let value in values) {
        world.print(value, target)
    }
}
```

### 泛型默认值参数

类似于函数默认值参数，泛型也可以有默认值参数，不同的是非默认值参数不能出现在参数包后面：

```vanillang
class HashSet<T, H = DefaultHash> { ... } # H is a generic

struct RingBuffer<T, Capacity = 16> { ... }

func broadcast<Ts..., Limit: int = 8>(values: Ts...) { ... }

broadcast<int, string, Limit: 4>(1, "a")
```

省略类别时支持类别推断，推断失败时报错，泛型名始终推断为 `generic`，无论它是否携带默认值参数。
型变不参与推断，需要时必须显式写出。

### 模块级运算符重载

支持为模块名提供调用和下标运算的重载，使用 `self` 而不是 `this` 在参数表达式中表示当前模块名：

```vanillang
# 语法示意，此处省略函数体
func op(self(steps..., action: func() -> void)) # vanillang.execute

# 调用方
import vanillang.execute.{
    self as exec,
    *
}

exec(As(@a), At(@s), Align("xyz")) {
    func() -> void
    doSomething()
}
```

与类型中的运算符重载不同，模块中的运算符重载是可以显式指定泛型实参的：

```vanillang
let hit = regex<"[a-z]+[0-9]*">(input)
```

关于泛型实参属于谁，可以使用这一条规则：实参总是优先属于它前面的名字，只有这个名字不可能有泛型参数时，才属于重载。

在当前模块内部，可以使用 `self` 关键字来调用模块内的运算符重载函数：

```vanillang
# vanillang.execute

func someFunc(msg: string) -> void {
    self(As(@r)) {
        func() -> void
        world.print(msg, @s)
    }
}
```

事实上，表达式中的 `self` 关键字表示的就是当前模块，可以通过 `self.foo` 这种语法访问模块下的标识符。

提供运算符重载的模块，尽量用单个单词命名，确实需要多个单词时，保持 `snake_case`，不建议让使用者用 `as` 改成 `camelCase`，比如 `import foo.loot_table as lootTable`。这样同一个模块在不同文件里会有两种写法，还会被误认成变量。

### 根包导入关键字

使用 `package` 关键字在导入路径开头表示当前模块所在的根包，与 `namespace` 不同，它与构建无关，只取决于模块所在的根包，也就是项目的名字：

```vanillang
import package.utils
```

### 级联调用

计划支持用箭头表示级联调用方法，并忽略返回值：

```vanillang
let bar = Bossbar("首领血量")
    ->setColor("red")
    ->setMax(100)
    ->addPlayer(player)
```

`->` 与 `.` 的优先级相同，左结合，表达式的值是接收者本身。

`case` 标签最外层不解析级联。

### 逗号分隔的 case

计划支持逗号分隔的 `case`，让多个 `case` 共用一条语句或一个表达式：

```vanillang
switch (day) {
    case 1, 2, 3, 4, 5 -> world.print("工作日")
    case 6, 7 -> world.print("周末")
}

let hostile = switch (let entity = target) {
    case Zombie, Skeleton, Creeper -> true
    default -> false
}
```

类型匹配时，如果一组类型构成继承体系，则收窄到它们的公共类型，否则不收窄。
`when` 守卫表达式只能写在最后，对整组生效。

解构时每个分支必须绑定相同的名字和类型：

```vanillang
case Move(target), Attack(target) -> face(target)
```

### Mixin 语法

使用 `mixin` 关键字声明一个可以混入自定义类型的实例方法、静态方法或运算符重载集合，使用 `with` 将其加入声明：

```vanillang
mixin IteratorOps<T> where typeof(this) extends Iterator<T> {
    override func count() -> int {
        let total = 0
        while (let item = next()) { total += 1 }
        return total
    }
}

struct Countdown implements Iterator<int> with IteratorOps<int> {
    left: int
    func init(left: this) {}

    override func next() -> int? {
        if (left <= 0) { return none }
        left -= 1
        return left
    }
}
```

注：
- Mixin 不是类型，但它遵循自定义类型的命名规范
- 不能混入接口
- 宿主自己声明了相同签名的方法时，以宿主为准；两个 Mixin 冲突时报错

### 函数体占位符

计划支持对模块级函数引入 `{ ... }` 来表示函数体占位符，以区分一个没有语言内实现的函数和一个不应该有函数体的签名。（例如接口方法）

默认情况下，这样的函数会被视为假函数，它只能在不求值的上下文中使用，例如 `typeof` 的内部，在求值的上下文中使用会报编译错误：

```vanillang
func exampleOf<T>() -> T { ... }

const optionalType<T> = requires(x: T) { x! }

type RemoveOptional<T> = T
type RemoveOptional<T> = typeof(exampleOf<T>()!) when optionalType<T>
```

在有特定元数据标注的情况下，它的语义取决于元数据，比如对于元函数来说可以是编译期原语：

```vanillang
metadata[primitive(1)]
meta readText(path: string) -> Result<string, string> { ... }
```

### 扩展占位符对任意具名基本类型变量取路径

计划支持对任意具名基本类型运行时变量取命令存储或记分板路径：

```vanillang
%(scoreboard:x)
%(storage:this.data)
%(score:config.limit.max)
```

占位符中的名称必须指向一个基本类型的具名变量，可以是局部变量、函数参数、模块级变量或成员，成员可以逐级访问。
如果路径要到运行时才确定，则将其编译为原版宏调用。

### 表达式作为宏参数

目前的内联命令块中的宏参数只能是变量名，计划支持任意表达式作为宏参数，就像写格式化字符串一样：

```vanillang
let x = 1
command { $tellraw @a $(x + 1) }
```

### 内联命令块表达式

和控制流表达式类似，内联命令块也可以成为表达式。它返回 `Command` 结构体类型，这是一个对字符串和宏参数捕获数组的封装，捕获的宏参数是 `string` 类型。它是延迟执行的，使用 `execute` 运行时实例方法执行，它可以成为常量表达式：

```vanillang
meta buildRow(count: int, block: string) -> Command {
    let result = Command()
    for (let i in 0..(count - 1)) result += command {
        $setblock ~$(i) ~ ~ $(block)
    }
    return result
}

func placeRow() -> void {
    buildRow(16, `minecraft:stone`).execute()
}
```

同样地，它优先解析成语句。
宏参数捕获按函数表达式的规则来就行，扩展占位符语法可以有限支持，但不能写变量路径。

### 反射

语言计划提供 `metainfo` 和 `runtimeinfo` 关键字分别获取静态反射和动态反射的信息，其中静态反射信息还可以通过 `from(...)` 语法转换回语言元素：

```vanillang
const metaInfo = metainfo(int)
static assert(metaInfo.isPrimitiveType()) # true
static assert(from(metaInfo) is int) # true

metadata[runtimeinfo]
class RuntimeClass {
    runtimeMember: int = 0
}

func runReflect() -> void {
    let runtimeObj = RuntimeClass()
    let runtimeInfo = runtimeinfo(runtimeObj)
    if (runtimeInfo.hasInstanceProperty("runtimeMember")) {
        world.print("Yes")
    }
}
```

其中，动态反射需要显式使用元数据 `runtimeinfo` 标注，否则编译器不会为它生成反射信息，基类标注后子类无需再标注。
`yield from` 按生成器语法解析，后面的括号是表达式的一部分。
`from` 可以写在成员访问处。