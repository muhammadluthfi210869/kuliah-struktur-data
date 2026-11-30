# Coursework: Data Structures & Programming Fundamentals

Assignments from my Informatics coursework, collected in one place: classic data structures in C
(linked lists, stacks, queues, trees), object-oriented design in Java, and a small Python scraper.
Each folder is a self-contained assignment. Compiled binaries (`.exe`, `.class`, `.pyc`) are not committed.

## Contents

### C: data structures

| # | Folder | What it does | Data structure |
|---|---|---|---|
| 01 | [`c/01-student-linked-list`](c/01-student-linked-list) | Sorted student list, insert and remove duplicates | Singly linked list |
| 02 | [`c/02-city-residents-array`](c/02-city-residents-array) | City & resident management | Array-based ADT |
| 03 | [`c/03-city-residents-linked-list`](c/03-city-residents-linked-list) | Same problem as 02, rebuilt without arrays | Linked list of linked lists |
| 04 | [`c/04-stack-decimal-to-binary`](c/04-stack-decimal-to-binary) | Decimal → binary conversion | Stack |
| 05 | [`c/05-queue-bank-teller`](c/05-queue-bank-teller) | Bank queue: take a number, serve, list | Queue |
| 06 | [`c/06-cafe-management`](c/06-cafe-management) | Café menu, order queue and revenue statistics | List + queue + stack |
| 07 | [`c/07-library-system`](c/07-library-system) | Library system comparing several implementations | Array, singly & doubly linked list, stack, queue |
| 08 | [`c/08-non-binary-tree`](c/08-non-binary-tree) | Pre/in/post/level-order traversal | Non-binary (n-ary) tree |
| 09 | [`c/09-binary-tree`](c/09-binary-tree) | Traversals, print & search | Binary tree |
| 10 | [`c/10-morse-code-tree`](c/10-morse-code-tree) | Text ⇄ Morse code encoder/decoder | Binary tree |

### Java: object-oriented design

| Folder | What it shows |
|---|---|
| [`java/design-patterns`](java/design-patterns) | Singleton, Factory, Adapter, Decorator, Observer, Strategy, wired together in `DesignPatternDemo` |
| [`java/cbo-lcom-metrics`](java/cbo-lcom-metrics) | Small classes used to measure coupling (CBO) and cohesion (LCOM) |

### Python

| Folder | What it does |
|---|---|
| [`python/web-scraping-basics`](python/web-scraping-basics) | Scrapes top Hacker News stories and a "best movies" list with BeautifulSoup |

## Running

**C** (GCC or Clang; each folder compiles on its own):

```bash
cd c/05-queue-bank-teller
gcc *.c -o app && ./app
```

Folders 02, 03 and 06 contain two versions of the program, and 07 links only the files it uses. Compile one entry point at a time:

```bash
# 02 / 03: ADT version vs. single-file version
gcc main_adt.c CityArray.c -o app          # 02 (ADT)
gcc city_residents.c -o app                # 02 (single file)
gcc main_adt.c CityList.c ElmtList.c -o app   # 03 (ADT)
# 06: modular version vs. single-file version
gcc main.c menu.c order_queue.c stack.c -o app
gcc cafe_management.c -o app
# 07: library system
gcc main.c perpustakaan.c sll_impl.c dll_impl.c array_impl.c -o app
```

**Java**

```bash
cd java/design-patterns
javac -d out $(find . -name "*.java") && java -cp out DesignPatternDemo
```

**Python**

```bash
cd python/web-scraping-basics
pip install requests beautifulsoup4 && python main.py
```

## Notes
- The Java sources compile with `javac`. The C build commands above have not been re-tested since the code was collected here.
- Original repositories were consolidated into this one and archived.
