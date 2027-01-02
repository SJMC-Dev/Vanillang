# Vanillang 关键字

Vanillang 关键字具有特殊用途，不可用作标识符，下面的表格列出了已经使用的关键字及其用法示例：

| 关键字       | 用途                                                       | 示例                                                                                                   |
| ------------ | ---------------------------------------------------------- | ------------------------------------------------------------------------------------------------------ |
| `let`        | 声明一个变量                                               | `let playersSelector = @a`、`let marker: Entity? = Entity.fromSelector(@n[type = "minecraft:marker"])` |
| `const`      | 声明一个编译时常量                                         | `const pi = 3.14`                                                                                      |
| `func`       | 声明一个函数，或表示一个函数类型注解的开头                 | `func getPlayerName(player: Player) -> string`                                                         |
| `return`     | 从函数中返回值或提前结束函数                               | `return`、`return 0`、`return @a[gamemode = "creative"]`                                               |
| `if`         | 条件语句开头                                               | `if (player.inDimension("minecraft:overworld"))`、`if (num == 1)`                                      |
| `unless`     | unless 语句开头                                            | `unless (let player = Player.fromSelector(@p)) return`                                                 |
| `else`       | 表示上一条件不满足                                         | `else return 0`、`else if (world.checkBlockState([-11, 63, 2], "minecraft:grass_block"))`              |
| `for`        | 变量循环控制                                               | `for (let i in 0..99)`、`for (let player: Player in players)`                                          |
| `while`      | 条件循环控制                                               | `while (n >= 1)`、`while (let entity = Entity.fromSelector(@n[sort = "random"]))`                      |
| `do`         | do-while 语句开头                                          | `do count += 1 while (count <= 100)`                                                                   |
| `label`      | 定义循环控制流的标签                                       | `label outerLoop`、`label innerLoop`                                                                   |
| `break`      | 跳出当前循环或跳出循环到标签处                             | `break`、`break outerLoop`                                                                             |
| `continue`   | 跳出本轮循环迭代                                           | `continue`                                                                                             |
| `switch`     | 表示选择语句                                               | `switch (num)`、`switch (let a = call(b))`                                                             |
| `case`       | 在 `switch` 语句中匹配表达式或类型                         | `case 1`、`case "Vanillang"`、`case Ok`、`case Error`                                                  |
| `default`    | 在 `switch` 语句中匹配所有未被 `case` 匹配的情况           | `default`                                                                                              |
| `when`       | 匹配子类实例时提供额外条件                                 | `case Ok when foo.value == 1`                                                                          |
| `try`        | 用于得到空值或错误时直接返回                               | `let player: Player = try Player.fromSelector(@r[tag = "candidate"])`                                  |
| `callee`     | 表示当前函数本身                                           | `return n * callee(n - 1)`                                                                             |
| `in`         | 遍历可迭代对象                                             | `for (let i in 0..9)`                                                                                  |
| `reload`     | 重新加载当前数据包，必须在函数体内使用                     | `func reloadDataPack() -> void { reload }`                                                             |
| `init`       | 声明构造器                                                 | `func init(value: int) { this.value = value }`                                                         |
| `command`    | 定义并立即执行一个内联命令块                               | `command { time set day }`                                                                             |
| `int`        | 表示整型                                                   | `let score: int = 0`、`func add(a: int, b: int) -> int`                                                |
| `long`       | 表示长整型                                                 | `let worldTime: long = 1000000000000L`                                                                 |
| `float`      | 表示单精度浮点型                                           | `let scale: float = 1.5`                                                                               |
| `double`     | 表示双精度浮点型                                           | `let distance: double = 3.5d`、`let y: double = 64.0D`                                                 |
| `bool`       | 表示布尔型，取值为 `true` 或 `false`                       | `let isNight: bool = false`、`func isOnline(player: Player) -> bool`                                   |
| `string`     | 表示字符串                                                 | `let name: string = "Steve"`                                                                           |
| `list`       | 表示列表                                                   | `let entities: list = [@p, @n[sort = "random", type =! "minecraft:player"]]`                           |
| `dict`       | 表示复合标签                                               | `let info: dict = {name: "Steve", in: "minecraft:overworld"}`                                          |
| `void`       | 表示函数没有返回值                                         | `func onLoad() -> void`                                                                                |
| `class`      | 声明一个引用类型                                           | `class GameStatus`、`class EntityDetector<T: type>`                                                    |
| `struct`     | 声明一个值类型                                             | `struct Float3 implements Stringable`                                                                  |
| `interface`  | 声明一个接口                                               | `interface Data`                                                                                       |
| `type`       | 声明一个类型别名或标明一个类型泛型参数                     | `type NamespaceId = string`, `enum Optional<T: type>`                                                  |
| `enum`       | 声明一个枚举类型                                           | `enum Color`、`enum Gamemode`                                                                          |
| `opaque`     | 声明一个不透明类型                                         | `opaque Entity`、`opaque Player extends Entity`                                                        |
| `extends`    | 继承一个基类                                               | `class Derived extends Base`                                                                           |
| `implements` | 实现一个或多个接口                                         | `class Text implements Data`                                                                           |
| `this`       | 指代当前实例对象                                           | `this.id = id`                                                                                         |
| `super`      | 指代上一层基类                                             | `super.getName()`                                                                                      |
| `private`    | 声明私有成员                                               | `private id: string`、`private func stepOnce() -> void`                                                |
| `protected`  | 声明保护成员                                               | `protected name: string`、`protected func setBaseClassPropertyValue() -> void`                         |
| `public`     | 声明公有成员，可省略                                       | `public func getName() -> string`                                                                      |
| `static`     | 标识一个静态成员                                           | `static gameStatus: string = "gaming"`                                                                 |
| `instanceof` | 判断一个实例是否为某个类或其子类，或为某个接口的实现类     | `if (player instanceof Entity)`                                                                        |
| `final`      | 声明一个类不能被继承                                       | `final class World`                                                                                    |
| `override`   | 标识一个成员函数覆盖了基类的同名函数                       | `override func getName() -> string`                                                                    |
| `none`       | 实例化一个表示空值的 `Optional`                            | `let optionalPlayer: Player? = none`                                                                   |
| `op`         | 声明一个运算符重载函数                                     | `func op(this + other: Float3) -> Float3`                                                              |
| `weak`       | 用于在类成员中打破循环引用，只能在类的实例属性中使用       | `private weak parent: Foo?`                                                                            |
| `true`       | 字面值为真                                                 | `let areAllPlayersOnline = true`                                                                       |
| `false`      | 字面值为假                                                 | `return false`                                                                                         |
| `import`     | 导入一个标识符或模块                                       | `import vanillang.math`、`import vanillang.ui.TextDisplayUi`                                           |
| `as`         | 重命名一个导入的标识符，不能与 * 搭配使用                  | `import vanillang.ui.ItemDisplayUi as Button`                                                          |
| `*`          | 导入一个模块下的所有顶层标识符，不能与 as 搭配使用         | `import vanillang.ui.*`                                                                                |
| `self`       | 表示当前模块                                               | `import vanillang.ui.{self, ItemDisplayUi, TextDisplayUi}`                                             |
| `package`    | 访问修饰符，表示只对所在的根包（项目）公开                 | `package func encodeSave(data: PlayerData) -> dict`                                                    |
| `metadata`   | 定义类、变量、函数等的元数据，供编译器识别并影响编译器行为 | `metadata[deprecated, nowarnings]`                                                                     |
| `version`    | 获取构建时的游戏版本或判断构建是否属于指定的版本或版本范围 | `const ver = version`、`if (version("26.3.."))`                                                        |
