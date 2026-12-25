#include "unity.h"
#include "ring_buffer.h"

static ring_buffer_t rb;

void setUp(void)    { rb_init(&rb); }   /* Unity calls this before every test */
void tearDown(void) { }

/* TODO (Lesson 3): replace each TEST_IGNORE_MESSAGE line with a real test. */
static void test_new_buffer_is_empty(void)
{ 
    uint32_t count = rb_count(&rb);
    uint8_t byte = 100U;
    bool is_empty = !rb_get(&rb, &byte);
    TEST_ASSERT_EQUAL_UINT32(0U, count);
    TEST_ASSERT_TRUE(is_empty);
    TEST_ASSERT_EQUAL_UINT8(100U, byte);     
}

static void test_bytes_come_out_in_order(void)
{
    uint8_t in_bytes[] = {10U, 20U, 30U};
    uint8_t out_byte = 0U;
    uint8_t array_size = sizeof in_bytes / sizeof in_bytes[0];

    for(uint8_t i = 0; i < array_size; i++)
    {
        bool put_success = rb_put(&rb, in_bytes[i]);
        TEST_ASSERT_TRUE(put_success);
    }

    for(uint8_t i = 0; i < array_size; i++)
    {
        bool get_success = rb_get(&rb, &out_byte);
        TEST_ASSERT_TRUE(get_success);
        TEST_ASSERT_EQUAL_UINT8(in_bytes[i], out_byte);
    }

     bool is_empty = !rb_get(&rb, &out_byte);
     TEST_ASSERT_TRUE(is_empty);
     TEST_ASSERT_EQUAL_UINT8(30U, out_byte); 
    
}

static void test_full_buffer_refuses_a_byte(void)       
{ 
    for(uint8_t i = 0; i < RB_SIZE; i++)
    {
        bool put_success = rb_put(&rb, i);
        TEST_ASSERT_TRUE(put_success);
    }

    uint32_t count = rb_count(&rb);
    TEST_ASSERT_EQUAL_UINT32(RB_SIZE, count);

    bool put_success = rb_put(&rb, 64U);
    TEST_ASSERT_FALSE(put_success);

    count = rb_count(&rb);
    TEST_ASSERT_EQUAL_UINT32(RB_SIZE, count);

    uint8_t out_byte = 100U;
    bool get_success = rb_get(&rb, &out_byte);
    TEST_ASSERT_TRUE(get_success);
    TEST_ASSERT_EQUAL_UINT8(0U, out_byte);
}

static void test_wraps_around_the_end(void)
{
    uint8_t out_byte = 193U;

    for(uint8_t i = 0; i < (3U * RB_SIZE)- 1U; i++)
    {
        bool put_success = rb_put(&rb, i);
        TEST_ASSERT_TRUE(put_success);

        bool get_success = rb_get(&rb, &out_byte);
        TEST_ASSERT_TRUE(get_success);
        TEST_ASSERT_EQUAL_UINT8(i, out_byte);

        put_success = rb_put(&rb, i + 1);
        TEST_ASSERT_TRUE(put_success);

        get_success = rb_get(&rb, &out_byte);
        TEST_ASSERT_TRUE(get_success);
        TEST_ASSERT_EQUAL_UINT8(i + 1, out_byte);
    }
}

static void test_counters_survive_32_bit_overflow(void)
{
    rb.head = UINT32_MAX;
    rb.tail = UINT32_MAX;

    uint8_t out_byte = 0U;
    
    bool put_success = rb_put(&rb, 10U);
    TEST_ASSERT_TRUE(put_success);

    uint32_t count = rb_count(&rb);
    TEST_ASSERT_EQUAL_UINT32(1U, count);

    bool get_success = rb_get(&rb, &out_byte);
    TEST_ASSERT_TRUE(get_success);
    TEST_ASSERT_EQUAL_UINT8(10U, out_byte);
    count = rb_count(&rb);
    TEST_ASSERT_EQUAL_UINT32(0U, count);
}

int main(void)
{
    UNITY_BEGIN();
    RUN_TEST(test_new_buffer_is_empty);
    RUN_TEST(test_bytes_come_out_in_order);
    RUN_TEST(test_full_buffer_refuses_a_byte);
    RUN_TEST(test_wraps_around_the_end);
    RUN_TEST(test_counters_survive_32_bit_overflow);
    return UNITY_END();
}
