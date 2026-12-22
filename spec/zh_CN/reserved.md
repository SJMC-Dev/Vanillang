# Vanillang 保留字及远期计划

这些词在 Vanillang 中禁用或保留给未来使用，不能用作标识符：

| 保留字           | 描述                                                                                       |
| ---------------- | ------------------------------------------------------------------------------------------ |
| `export`         | 原本用于导出一个标识符，现已不使用，暂时保留                                               |
| `async`、`await` | 用于异步控制，`onLoad`、`onTick` 和 `onBuild` 不能是 `async` 的                            |
| `yield`、`from`  | 用于生成器语法                                                                             |
| `abstract`       | 暂时不打算加入抽象类，但未来可能加入                                                       |
| `decorate`       | 用于调用装饰器                                                                             |
| `record`         | 纯数据类型，是 `struct` 的语法糖，默认构造器的参数按成员声明顺序排列，构造时依次赋值给成员 |
| `assert`         | 用于断言检查                                                                               |
| `typeof`         | 用于获取一个表达式的类型，只能放在类型注解上下文中，表达式不会被求值                       |
| `typename`       | 返回一个类型的限定名字符串                                                                 |
| `defer`          | 用于修饰一个在当前块级作用域结束时执行的语句                                               |
| `meta`           | 用于声明一个元函数，也就是编译期执行的函数                                                 |
| `shell`          | 上下文关键字，用于在元函数中定义并立即执行一个 shell 脚本，仅限标准库使用                  |
| `macro`          | 用于声明一个 AST 宏                                                                        |
| `expr`           | 上下文关键字，在宏声明中表示一个 AST 层面上的表达式                                        |
| `stmt`           | 上下文关键字，在宏声明中表示一个 AST 层面上的语句                                          |
| `decl`           | 上下文关键字，在宏声明中表示一个 AST 层面上的声明                                          |
| `type`           | 上下文关键字，在宏声明中表示一个 AST 层面上的类型注解                                      |
| `where`          | 表示泛型约束的开始                                                                         |
| `when`           | 表示泛型特化的开始                                                                         |
| `countof`        | 用于获取一个参数包的参数个数                                                               |
| `requires`       | 用于表示一个基于语法与语义合法性的泛型约束常量表达式，类型为 `Concept`                     |
| `shad`           | 用于声明一个资源包着色器函数，`shader` 计划作为标准库的一个模块名，所以用 `shad`           |
| `uniform`        | 用于声明一个跨调用一致的变量，只能在着色器中使用                                           |
| `comp`           | 用于声明一个编译期执行的 GPU 函数，核函数不设专门的函数类别，由标准库实现                  |
| `get`、`set`     | 上下文关键字，用于声明访问器                                                               |
| `!`              | 非空断言运算符，用于获取 `Optional<T>` 包装的对象，如果对象为 `none` 则禁用数据包          |
| `...`            | 泛型参数或函数参数包与解包语法                                                             |

## 已有计划简要清单

### 基本类型的内建方法语法糖

标准库可以使用 `metadata[method]` 标注一个第一个参数为基本类型的函数，标注后对基本类型使用方法语法，相当于直接把值作为第一个参数调用函数，同时不影响函数原本的用法。标准库保证所有可以成为基本类型内建方法的函数在不同作用域内是不重名的。

### 文档注释

以 `#**` 开头的注释会被视为文档注释，和多行注释一样以 `*#` 结尾，文档注释除首行外，每行应该以 `*` 开头，后面的内容视为 Markdown 文本。

### 值泛型参数与泛型特化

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

struct Factorial<N: int> when N == 0 {
    static value: int = 1
}
```

其中，泛型约束和特化条件表达式的类型必须是 `Concept`，该类型在标准库模块 `vanillang.concept` 中，提供运算符 `&` 和 `|` 的重载，以及接收 `bool` 的构造器和到 `bool` 的类型转换运算符重载。

`Concept` 与 `bool` 的相互转换都是 `implicit` 的

### 泛型变量及常量声明与语言级泛型约束

计划支持为 `let` 和 `const` 提供泛型参数，带来更强大的泛型系统。
计划加入 `requires` 表达式，它的类型是 `Concept`，用于合法性检查，参考以下用例：

```vanillang
const addable<T: type> = requires(a: T, b: T) { a + b }

func add<T: type>(a: T, b: T) where addable<T> -> T {
    return a + b
}
```

`requires` 表达式作为函数调用的最后一个参数时，可以尾随，语法类似于函数表达式：

```vanillang
const myConcept<T: type>: Concept = call(arg) {
    requires(x: T)
    x[0] = 1
}
```

### 元函数与编译期计算

通过使用关键字 `meta` 来声明元函数，表示函数的执行是在编译期完成的，特性如下：

- 不能调用普通函数
- 不支持内联命令块
- 可以使用 `shell` 关键字定义脚本，语法类似于内联命令块，但括号中传入的是 shell 的名字，比如 `"bash"`
- `const` 声明的变量在元函数中可计算
- 普通函数调用时只接收常量表达式

未来会将常量表达式放宽，并定义合法性检查。

签名为 `onBuild()` 的元函数会在构建时自动执行，它必须返回 `void`。

通过使用关键字 `comp` 来声明编译期并行计算函数，它默认会在 GPU 上运行，标准库会提供 `Invocation` 类型，当函数的第一个参数为 `Invocation` 类型时，它可以作为核函数在编译期启动。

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

### 宏

和原版的函数宏不同，Vanillang 宏是一种 AST 宏，它有自己的符号，可以像函数调用一样使用，但实际上进行的是 AST 替换，语法检查在替换后进行。

示例：

```vanillang
macro square(x: expr) {
    x * x
}
```

### 装饰器

分为函数装饰器和宏装饰器，都用于装饰声明，其中类型声明只能使用宏装饰器，函数声明和变量声明可以使用宏装饰器或函数装饰器。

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
```