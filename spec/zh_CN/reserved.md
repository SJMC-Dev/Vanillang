# Vanillang 保留字及远期计划

这些词在 Vanillang 中禁用或保留给未来使用，不能用作标识符：

| 保留字           | 描述                                                                                   |
| ---------------- | -------------------------------------------------------------------------------------- |
| `export`         | 原本用于导出一个标识符，现已不使用，暂时保留                                           |
| `lambda`         | 用于函数表达式                                                                         |
| `async`、`await` | 用于异步控制                                                                           |
| `yield`、`from`  | 用于生成器语法                                                                         |
| `abstract`       | 暂时不打算加入抽象类，但未来可能加入                                                   |
| `decorate`       | 用于调用装饰器                                                                         |
| `record`         | 用于声明一个非名义的结构类型的名字                                                     |
| `assert`         | 用于断言检查                                                                           |
| `typeof`         | 用于获取一个表达式的类型，只能放在类型注解上下文中，用于显式类型推断，表达式不会被求值 |
| `defer`          | 用于修饰一个在当前块级作用域结束时执行的语句                                           |
| `asset`          | 用于声明一类数据包或资源包中的静态资源，该声明的实例会被编译为非 mcfunction 格式的文件 |
| `meta`           | 用于声明一个元函数，也就是编译期执行的函数                                             |
| `shell`          | 用于在元函数中定义并立即执行一个 shell 脚本                                            |
| `macro`          | 用于声明一个 AST 宏                                                                    |
| `expr`           | 上下文关键字，在宏声明中表示一个 AST 层面上的表达式                                    |
| `stmt`           | 上下文关键字，在宏声明中表示一个 AST 层面上的语句                                      |
| `decl`           | 上下文关键字，在宏声明中表示一个 AST 层面上的声明                                      |
| `type`           | 上下文关键字，在宏声明中表示一个 AST 层面上的类型注解                                  |
| `where`          | 表示泛型约束的开始                                                                     |
| `when`           | 表示泛型特化的开始                                                                     |
| `requires`       | 用于表示单个泛型参数需要满足的约束                                                     |
| `constraint`     | 用于表示一个基于语法与语义合法性的泛型约束常量表达式，类型为 `bool`                    |
| `shad`           | 用于声明一个资源包着色器函数，`shader` 计划作为标准库的一个模块名，所以用 `shad`       |
| `uniform`        | 用于声明一个跨调用一致的变量，只能在着色器中使用                                       |
| `!`              | 非空断言运算符，用于获取 `Optional<T>` 包装的对象，如果对象为 `none` 则禁用数据包      |
| `...`            | 泛型参数或函数参数包与解包语法                                                         |

## 已有计划简要清单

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

### 泛型变量及常量声明与语言级泛型约束

计划支持为 `let` 和 `const` 提供泛型参数，带来更强大的泛型系统。
计划加入 `requires` 关键字，作为一种泛型约束类别，它接收一个类型为 `bool` 的编译时常量，该常量在泛型实例化时求值。同时计划加入 `constraint` 表达式，用于合法性检查，参考以下用例：

```vanillang
const addable<T: type> = constraint(a: T, b: T) { a + b }

func add<T: type>(a: T, b: T) where T requires addable<T> -> T {
    return a + b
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

### lambda 表达式与尾随语法

基本语法如下：

```text
lambda(参数列表) [-> 返回值] { 函数体 }
```

它是一个 `Function<F: type, T: type>` 类型的值，其中 `F` 是函数类型，`T` 是结构类型，调用通过 `()` 运算符重载实现。

用法示例：

```vanillang
let add = lambda(a, b) -> typeof(a + b) { return a + b }
```

支持尾随语法，仅在函数调用表达式后面使用，如果尾随 `lambda` 是唯一参数，那么调用表达式括号可省略。


```text
{ (参数列表) [-> 返回值]
    函数体
}
```

示例：

```vanillang
addCallback { () -> void
    doSomething()
}

map(a) { (a) -> a
    return doSomething(a)
}

pack { (a, b)
    return makeBox(a, b)
}
```

### 结构类型

结构类型一定是纯数据的值类型，具有相同形状的结构类型视为相同，`record` 用于给结构类型起别名。

示例：

```vanillang
record PlayerCountInDimension {
    overworld: int
    nether: int
    theEnd: int
}
```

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
func debugOutput(f: () -> void, msg: string) -> () -> void {
    world.print(msg)
    return f
}

decorate(debugOutput("Calling"))
func foo() {
    doSomething()
}
```