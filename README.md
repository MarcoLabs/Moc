# mocc

A small meta-object compiler for C++. mocc is a source-to-source step that rewrites extra keywords into plain C++ before your compiler sees the code.

It currently adds three keywords:

- [`interface`](#interface) declares a class made of pure virtual methods.
- [`match`](#match) is a `switch`-like construct, inspired by Rust, that can return a value.
- [`defer`](#defer) postpones a statement or block until the end of the enclosing scope.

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

## `defer`

`defer` runs code when the enclosing scope ends, which keeps cleanup next to the code that needs it. It accepts either a one-liner or a block:

```cpp
void process()
{
	char* buffer = new char[1024];
	defer delete[] buffer;

	std::FILE* file = std::fopen("data.txt", "r");
	defer
	{
		if (file)
		{
			std::fclose(file);
		}
	}

	read(file, buffer);
}
```

When `process` ends, the file is closed first and the buffer is deleted second: deferred code runs in reverse order of declaration. It also runs on an early `return`, and when an exception propagates out of the scope and is caught further up.

### Control statements need a block

A one-liner cannot start with `if`, `for`, `while`, `switch`, `do` or `try`. mocc stops with an error before the compiler runs:

```cpp
defer if (file) std::fclose(file);
```

Put the statement inside a block instead:

```cpp
defer
{
	if (file)
	{
		std::fclose(file);
	}
}
```

### Nesting

A `defer` can contain another `defer`. The inner one runs when the outer deferred block ends:

```cpp
defer
{
	defer std::puts("third");
	defer std::puts("second");
	std::puts("first");
}
```

### How it is translated

Each `defer` becomes a local object that holds a lambda and calls it from its destructor:

```cpp
Defer defer0{[&]()
{
	delete[] buffer;
}};
```

If a file uses `defer`, mocc adds the needed include at the top:

```cpp
#include "Defer.h"
```

Files without `defer` don't get the include.

### Things to keep in mind

- `defer` can only be used inside a function.
- Variables are captured by reference, so deferred code sees their values at the time it runs, not at the `defer` line.
- The scope is the nearest enclosing one. In `if (ready) defer stop();`, that is the `if` itself, so `stop()` runs immediately.
- `return` inside a deferred block only leaves that block. It does not return from the enclosing function.
- Don't let an exception escape deferred code. It is thrown from a destructor, so the program terminates.

## Editor support

`interface`, `match` and `defer` are not valid C++, so mocc uses a stub header, force-included through `.clangd`, to help clangd parse the source. Camko sets this up when mocc is enabled.