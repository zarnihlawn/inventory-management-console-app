## Inventory Management Console App (C++)

This project is a simple **inventory management console application** written in C++.  
It allows you to:

- **Add** new products to a binary data file.
- **Modify** an existing product by ID (edit or delete a single record).
- **Display** all stored products.
- **Exit** the program cleanly.

Product records are stored in a binary file named `PRODUCT.dat`. Each record contains:

- **ID** (`char[10]`)
- **Name** (`char[50]`)
- **Type** (`char[20]`) – limited to: `Electronics`, `Furniture`, `Household`
- **Quantity** (`int`)

The project is provided in two IDE setups:

- `Replit_Web/` – version targeted at running in **Replit**.
- `VSCode_Linux_GNU/` – version targeted at **VS Code on Linux** (GNU g++).

The core logic in both is the same; the difference is mainly in editor/IDE configuration.

---

## 1. Features

- **Menu‑driven interface**
  - `1` – Add a new product (append to `PRODUCT.dat`).
  - `2` – Modify an existing product:
    - **Edit** one record by ID.
    - **Delete** one record by ID.
  - `3` – Display all product records.
  - `4` – Exit.

- **Product validation**
  - Product `type` must be one of:
    - `Electronics`
    - `Furniture`
    - `Household`
  - If an invalid type is entered, the program reports an error and **does not** write the record.

- **Binary file storage**
  - Records are written/read in binary using `fstream`.
  - When deleting, a temporary file `TEMP.dat` is used, then renamed to `PRODUCT.dat`.

- **Colored console output**
  - ANSI escape codes (\x1B[…m) are used to color prompts and messages for clarity.

---

## 2. Project Structure

- **`Replit_Web/`**
  - `main.cpp` – full C++ source code for use on Replit.
  - `.ccls-cache/`, `.cache/` and other generated/IDE helper files (can be ignored).

- **`VSCode_Linux_GNU/`**
  - `Zarni Hlawn HDIT Class-D (COS212)/`
    - `src/main.cpp` – same main C++ source compiled locally.
    - `.vscode/`
      - `tasks.json` – build task configuration (e.g. g++ compile command).
      - `launch.json` – debug launcher settings.
      - `c_cpp_properties.json` – include paths and IntelliSense configuration.
      - `settings.json` – VS Code workspace‑specific settings.

---

## 3. Building and Running

### 3.1. Using g++ on Linux (VSCode_Linux_GNU)

From a terminal, you can compile and run the VS Code version directly:

```bash
cd "VSCode_Linux_GNU/Zarni Hlawn HDIT Class-D (COS212)"

# Compile
g++ -std=c++11 -Wall -Wextra -O2 src/main.cpp -o inventory_app

# Run
./inventory_app
```

If you prefer using VS Code:

- **Open folder** `VSCode_Linux_GNU/Zarni Hlawn HDIT Class-D (COS212)` in VS Code.
- Press **Ctrl+Shift+B** (or use **Terminal → Run Build Task…**) to build using `tasks.json`.
- Use **Run and Debug** panel (F5) to start the compiled program with `launch.json`.

### 3.2. Running on Replit (Replit_Web)

On Replit:

- Create/import a C++ project.
- Upload the contents of `Replit_Web/` (at minimum, `main.cpp`).
- Ensure the Replit run command compiles and runs `main.cpp`, for example:

```bash
g++ -std=c++11 main.cpp -o main && ./main
```

Then click **Run** in the Replit UI.

---

## 4. How the Program Works

- **Class `product`**
  - Holds `id`, `name`, `type`, and `quantity`.
  - `AddData()` – prompts user and fills the fields.
  - `DisplayData()` – prints one line summary of the product.
  - `ModifyData()` – prompts for new values and updates current record.
  - `LimitProductType()` – virtual; base version just prints an error placeholder.

- **Class `limitProductType` (derived from `product`)**
  - Overrides `LimitProductType()` to check that `type` is one of the allowed values.
  - If invalid, prints an error and prevents writing to the file.

- **Main flow**
  - Shows a colored menu and reads user choice.
  - **Add (`1`)**
    - Opens `PRODUCT.dat` in binary append mode.
    - Repeatedly calls `AddData()` and validates type.
    - On valid type, writes the `product` object to `PRODUCT.dat`.
  - **Modify (`2`)**
    - Asks whether to **Edit** or **Delete** one record.
    - **Edit**:
      - Opens `PRODUCT.dat` with `ios::in | ios::out | ios::binary`.
      - Searches for the record by ID.
      - Calls `ModifyData()` and, if type is valid, overwrites the record in place.
    - **Delete**:
      - Copies all records except the one with the target ID into `TEMP.dat`.
      - Replaces `PRODUCT.dat` with `TEMP.dat` if the record was found.
  - **Display (`3`)**
    - Reads `PRODUCT.dat` sequentially and prints all records with `DisplayData()`.
  - **Exit (`4`)**
    - Prints a goodbye message and terminates.

---

## 5. Input Notes and Conventions

- **Strings** (ID, name, type) are read using `cin >>`, so they:
  - Cannot contain spaces (use single tokens like `P001`, `Table`, `Electronics`).
- **Type values** are **case‑sensitive** and must exactly match:
  - `Electronics`, `Furniture`, or `Household`.
- The binary file `PRODUCT.dat` is created in the **working directory where you run the executable**.

---

## 6. Cleaning Build Artifacts

- If you compile locally, you might have:
  - `inventory_app` (or `main`) – the compiled executable.
  - `PRODUCT.dat`, `TEMP.dat` – data files.
- To remove them:

```bash
rm -f inventory_app main PRODUCT.dat TEMP.dat
```

This will not affect your source code.

---

## 7. Extending the Project

Some ideas for future improvements:

- **Stronger validation**
  - Enforce non‑negative quantities.
  - Normalize / validate IDs.
- **Search and filter**
  - Search by `type`, `name`, or quantity range.
- **Better input handling**
  - Use `std::string` and `getline()` to support spaces in names.
- **User interface**
  - Add clear screen between operations.
  - Add summary statistics (total items, per‑type counts).

Both `Replit_Web/` and `VSCode_Linux_GNU/` share the same core logic, so most feature changes should be made in **both** `main.cpp` files to keep them in sync.

