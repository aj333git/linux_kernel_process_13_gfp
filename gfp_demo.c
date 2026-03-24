#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/slab.h>
#include <linux/mm.h>
#include <linux/gfp.h>
#include <linux/interrupt.h>

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Demo");
MODULE_DESCRIPTION("GFP Flags Demo");

/* 1. Normal allocation */
static void test_gfp_kernel(void)
{
    char *buf = kmalloc(128, GFP_KERNEL);
    if (buf) {
        strcpy(buf, "GFP_KERNEL allocation");
        printk(KERN_INFO "%s\n", buf);
        kfree(buf);
    }
}

/* 2. Atomic allocation (simulate interrupt-safe usage) */
static void test_gfp_atomic(void)
{
    char *buf = kmalloc(128, GFP_ATOMIC);
    if (buf) {
        printk(KERN_INFO "GFP_ATOMIC allocation success\n");
        kfree(buf);
    }
}

/* 3. Zeroed allocation */
static void test_gfp_zero(void)
{
    int *arr = kmalloc(5 * sizeof(int), GFP_KERNEL | __GFP_ZERO);
    if (arr) {
        printk(KERN_INFO "First value (should be 0): %d\n", arr[0]);
        kfree(arr);
    }
}

/* 4. No filesystem */
static void test_gfp_nofs(void)
{
    void *buf = kmalloc(256, GFP_NOFS);
    if (buf) {
        printk(KERN_INFO "GFP_NOFS allocation success\n");
        kfree(buf);
    }
}

/* 5. No I/O */
static void test_gfp_noio(void)
{
    void *buf = kmalloc(256, GFP_NOIO);
    if (buf) {
        printk(KERN_INFO "GFP_NOIO allocation success\n");
        kfree(buf);
    }
}

/* 6. DMA allocation */
static void test_gfp_dma(void)
{
    void *buf = kmalloc(256, GFP_DMA);
    if (buf) {
        printk(KERN_INFO "GFP_DMA allocation success\n");
        kfree(buf);
    }
}

/* 7. Page allocation */
static void test_alloc_pages(void)
{
    struct page *pg = alloc_pages(GFP_KERNEL, 0);
    if (pg) {
        printk(KERN_INFO "alloc_pages success\n");
        __free_pages(pg, 0);
    }
}

/* Module init */
static int __init gfp_demo_init(void)
{
    printk(KERN_INFO "GFP Demo Module Loaded\n");

    test_gfp_kernel();
    test_gfp_atomic();
    test_gfp_zero();
    test_gfp_nofs();
    test_gfp_noio();
    test_gfp_dma();
    test_alloc_pages();

    return 0;
}

/* Module exit */
static void __exit gfp_demo_exit(void)
{
    printk(KERN_INFO "GFP Demo Module Unloaded\n");
}

module_init(gfp_demo_init);
module_exit(gfp_demo_exit);
