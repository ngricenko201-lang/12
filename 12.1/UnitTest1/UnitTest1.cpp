#include "pch.h"
#include "CppUnitTest.h"
#include "../12.1/12.cpp"
#include <cstdio>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTestLab121
{
    TEST_CLASS(UnitTestLab121)
    {
    public:

        TEST_METHOD(TestProcessBINMixed)
        {
            const char* in = "test_in1.bin";
            const char* out = "test_out1.bin";
            string src = "a1B,c 9Z!x";
            {
                ofstream f(in, ios::binary);
                for (size_t i = 0; i < src.length(); i++)
                    f.write(&src[i], sizeof(char));
            }

            int k = ProcessBIN(in, out);

            string res;
            {
                ifstream g(out, ios::binary);
                char c;
                while (g.read(&c, sizeof(char)))
                    res += c;
            }
            remove(in);
            remove(out);

            Assert::AreEqual(6, k);
            Assert::AreEqual(string("aBcZx"), res.substr(0, 5));
            Assert::AreEqual((size_t)6, res.length() + 1);
        }

        TEST_METHOD(TestProcessBINNoLetters)
        {
            const char* in = "test_in2.bin";
            const char* out = "test_out2.bin";
            string src = "123 !?";
            {
                ofstream f(in, ios::binary);
                for (size_t i = 0; i < src.length(); i++)
                    f.write(&src[i], sizeof(char));
            }

            int k = ProcessBIN(in, out);

            string res;
            {
                ifstream g(out, ios::binary);
                char c;
                while (g.read(&c, sizeof(char)))
                    res += c;
            }
            remove(in);
            remove(out);

            Assert::AreEqual(0, k);
            Assert::IsTrue(res.empty());
        }

        TEST_METHOD(TestProcessBINNoFile)
        {
            int k = ProcessBIN("no_such_file_12_1.bin", "test_out3.bin");
            remove("test_out3.bin");
            Assert::AreEqual(-1, k);
        }
    };
}