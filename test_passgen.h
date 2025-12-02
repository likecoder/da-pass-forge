#ifndef TEST_PASSGEN_H
#define TEST_PASSGEN_H

#include <iostream>
#include <string>
#include <vector>
#include <cassert>

// 测试函数声明
void test_random_generator();
void test_char_pool();
void test_forced_inclusion();
void test_phrase_generation();
void test_strength_assessment();
void test_batch_generation();
void test_edge_cases();

// 运行所有测试
int run_all_tests();

#endif // TEST_PASSGEN_H