# GFP Flags Demonstration (Linux Kernel Module)

This kernel module demonstrates how different **GFP (Get Free Pages)** flags work in Linux memory allocation.

It helps understand:
- Context-aware allocations
- Sleep vs non-sleep constraints
- Special-purpose memory zones (DMA, no I/O, etc.)
- Page-level allocation APIs

---

## Build & Run

```bash
make

sudo /usr/src/linux-headers-$(uname -r)/scripts/sign-file sha256 \
~/kernel_keys/MOK.key ~/kernel_keys/MOK.crt gfp_demo.ko

sudo insmod gfp_demo.ko
dmesg | tail

sudo rmmod gfp_demo
```

---

## What This Module Demonstrates

- GFP_KERNEL → normal allocation
- GFP_ATOMIC → interrupt-safe allocation
- __GFP_ZERO → zero-initialized memory
- GFP_NOFS → filesystem-safe allocation
- GFP_NOIO → no I/O allocation
- GFP_DMA → DMA-capable memory
- alloc_pages → page-level allocation

---

## GFP Flags Overview

| Context               | Correct Flag |
|----------------------|-------------|
| Normal kernel code   | GFP_KERNEL  |
| Interrupt / spinlock | GFP_ATOMIC  |
| Filesystem           | GFP_NOFS    |
| Block layer          | GFP_NOIO    |
| Need zero memory     | __GFP_ZERO  |

---

## Flag Details

### GFP_KERNEL
- Most commonly used
- Can sleep (blocking allowed)
- Used in normal process context

### GFP_ATOMIC
- Cannot sleep
- Used in:
  - Interrupt handlers
  - Spinlock-held sections

### GFP_USER
- Used for user-space related allocations
- Can sleep
- Lower priority than GFP_KERNEL

### GFP_HIGH
- Accesses emergency memory reserves
- Used in critical situations

### GFP_DMA
- Allocates DMA-capable memory
- Required for certain hardware devices

### GFP_NOIO / GFP_NOFS
- GFP_NOIO → No disk I/O allowed
- GFP_NOFS → Prevents filesystem recursion

### Zeroed Allocation
- GFP_KERNEL | __GFP_ZERO
- Memory is initialized to zero (similar to `calloc`)

---

## Key Concept

The most important distinction:

- Can sleep → use `GFP_KERNEL`
- Cannot sleep → use `GFP_ATOMIC`

---

## Expected Kernel Output (Markdown Table)

| Output line                     | Meaning                      |
|-------------------------------|------------------------------|
| `GFP Demo Module Loaded`      | Module initialization ran     |
| `GFP_KERNEL allocation`       | Normal allocation worked      |
| `GFP_ATOMIC allocation success` | Atomic allocation worked    |
| `First value (should be 0): 0` | Zeroed memory confirmed      |
| `GFP_NOFS allocation success` | Filesystem-safe allocation   |
| `GFP_NOIO allocation success` | No-I/O allocation            |
| `GFP_DMA allocation success`  | DMA memory allocated         |
| `alloc_pages success`         | Page allocator worked        |

---

## Expected Kernel Output (ASCII Table)

```
+-------------------------------+------------------------------+
| Output line                   | Meaning                      |
+-------------------------------+------------------------------+
| GFP Demo Module Loaded        | Module initialization ran    |
| GFP_KERNEL allocation         | Normal allocation worked     |
| GFP_ATOMIC allocation success | Atomic allocation worked     |
| First value (should be 0): 0  | Zeroed memory confirmed      |
| GFP_NOFS allocation success   | Filesystem-safe allocation   |
| GFP_NOIO allocation success   | No-I/O allocation            |
| GFP_DMA allocation success    | DMA memory allocated         |
| alloc_pages success           | Page allocator worked        |
+-------------------------------+------------------------------+
```

---

## Learning Outcome

After running this module, you will understand:

- When the kernel can block vs must not block
- How memory allocation behaves in different contexts
- Why incorrect GFP flags can crash or deadlock the system
- Basics of the Linux page allocator

---

## Notes

- Requires Secure Boot module signing (if enabled)
- Tested on modern Linux kernels
- Intended for educational and debugging purposes only

