# mocc

A small meta-object compiler for C++. mocc is a source-to-source step that rewrites extra keywords into plain C++ before your compiler sees the code.

It currently adds two keywords:

- [`interface`](#interface) declares a class made of pure virtual methods.
- [`match`](#match) is a `switch`-like construct, inspired by Rust, that can return a value.

## Usage with Camko

Enable mocc in `camko.toml`:

```toml
[moc]
enable-moc = true
```

Camko then installs mocc, adds the mocc stub header to `.clangd`, and runs every project file through mocc before building.

## `interface`

```cpp
interface Drawable
{
	void draw();
	void resize(int width, int height);
};
```

Every method inside an `interface` becomes a pure virtual method. You don't write `virtual` or `= 0` yourself or declare the destructor virtual. The result is roughly:

```cpp
class Drawable
{
public:
	virtual ~Drawable() = default;
	
	virtual void draw() = 0;
	virtual void resize(int width, int height) = 0;
};
```

An interface can also contain fields of any kind.

Forward declarations work as you would expect:

```cpp
interface Drawable;
```

## `match`

```cpp
int code = match (command)
{
case Command::Start:
	start();
case Command::Stop:
	stop();
case Command::Reset:
{
	reset();
}
case Command::Quit:
	return 5;
default:
	return -1;
};
```

### How it differs from `switch`

- No `break` is needed.
- There is no fall-through.
- It can produce a value.
- It is not required to be exhaustive.

### How it is translated

A `match` becomes a series of independent `if` statements, not a `switch`:

```cpp
if (command == Command::Start)
{
	start();
}
if (command == Command::Stop)
{
	stop();
}
```

As a result, any type that can be compared with `==` can be matched.

Because the checks are independent, a value that compares equal to more than one case runs each matching branch in order, until one of them returns. This normally doesn't happen, but a custom `operator==` can make it possible.

`default` runs when no case matched.

### Returning values

`return` inside a `match` sets the value of the `match`. It does not return from the enclosing function.

If at least one branch returns a value, a branch that doesn't return one produces a default-constructed value instead. In the example above, `Command::Start` yields `0`.

> **Warning:** if the result type cannot be default-constructed, reaching a branch without a `return` is a runtime error. The program crashes, typically with:
>
> ```
> Illegal instruction (core dumped)
> ```
>
> Return a value from every branch when using such types.

## Editor support

`interface` and `match` are not valid C++, so mocc uses a stub header, force-included through `.clangd`, to help clangd parse the source. Camko sets this up when mocc is enabled.
