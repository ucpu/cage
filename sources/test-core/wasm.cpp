#include <cmath>

#include <cage-core/concurrent.h>
#include <cage-core/wasm.h>

#include "main.h"

PointerRange<const uint8> sums_wasm();
PointerRange<const uint8> strings_wasm();
PointerRange<const uint8> natives_wasm();
PointerRange<const uint8> foo_wasm();
PointerRange<const uint8> exceptions_wasm();

namespace
{
	void printModuleDetails(WasmModule *module)
	{
		CAGE_LOG(SeverityEnum::Info, "wasm", "imports:");
		for (const auto &it : module->symbolsImports())
			CAGE_LOG_CONTINUE(SeverityEnum::Info, "wasm", Stringizer() + it.moduleName + " " + it.kind + " " + it.name + (it.linked ? "" : " not-linked"));
		CAGE_LOG(SeverityEnum::Info, "wasm", "exports:");
		for (const auto &it : module->symbolsExports())
			CAGE_LOG_CONTINUE(SeverityEnum::Info, "wasm", Stringizer() + it.kind + " " + it.name);
	}

	bool test(float a, float b)
	{
		return std::abs(a - b) < 1e-5f;
	}

	bool test(double a, double b)
	{
		return std::abs(a - b) < 1e-12;
	}

	bool testStr(WasmInstance *inst, WasmPtr wasmAddr, const String &s)
	{
		if (!wasmAddr)
			return s == "";
		WasmBuffer buf = inst->adapt(wasmAddr, inst->strLen(wasmAddr) + 1);
		return buf.read() == s;
	}

	void testSimpleFunctions()
	{
		CAGE_TESTCASE("simple functions");
		Holder<WasmModule> mod = newWasmModule(sums_wasm().cast<const char>());
		printModuleDetails(+mod);
		Holder<WasmInstance> inst = wasmInstantiate(mod.share());
		{
			WasmFunction f = inst->function<sint32(sint32, sint32)>("sum_int32");
			CAGE_TEST(f(13, 42) == 13 + 42);
			CAGE_TEST(f(5, 7) == 5 + 7);
			CAGE_TEST(f(10, -5) == 10 - 5);
		}
		{
			WasmFunction f = inst->function<sint64(sint64, sint64)>("sum_int64");
			CAGE_TEST(f(13, 42) == 13 + 42);
			CAGE_TEST(f(5'000'000'000'000, 7) == 5'000'000'000'000 + 7);
			CAGE_TEST(f(10, -5'000'000'000'000) == 10 - 5'000'000'000'000);
		}
		{
			WasmFunction f = inst->function<float(float, float)>("sum_float");
			CAGE_TEST(test(f(13.1f, 42.6f), 13.1f + 42.6f));
			CAGE_TEST(test(f(0.5f, 0.7f), 0.5f + 0.7f));
			CAGE_TEST(test(f(0.5f, -0.7f), 0.5f - 0.7f));
			CAGE_TEST(test(f(3e7f, 4e5f), 3e7f + 4e5f));
			CAGE_TEST(test(f(3e7f, 4e-5f), 3e7f + 4e-5f));
		}
		{
			WasmFunction f = inst->function<double(double, double)>("sum_double");
			CAGE_TEST(test(f(13.1, 42.6), 13.1 + 42.6));
			CAGE_TEST(test(f(0.5, 0.7), 0.5 + 0.7));
			CAGE_TEST(test(f(0.5, -0.7), 0.5 - 0.7));
			CAGE_TEST(test(f(3e7, 4e5), 3e7 + 4e5));
			CAGE_TEST(test(f(3e7, 4e-5), 3e7 + 4e-5));
		}
		{
			WasmFunction f = inst->function<sint32()>("get_number");
			CAGE_TEST(f() == 42);
			CAGE_TEST(f() == 42);
			CAGE_TEST(f() == 42);
		}
		{
			WasmFunction f = inst->function<void(sint32)>("give_number");
			f(42);
			f(43);
			f(44);
		}
		{
			WasmFunction f = inst->function<sint32(sint32, sint32)>("div_int32");
			CAGE_TEST(f(19, 5) == 19 / 5);
			CAGE_TEST(f(20, 5) == 20 / 5);
			CAGE_TEST(f(21, 5) == 21 / 5);
			CAGE_TEST(f(-20, 5) == -20 / 5);
			CAGE_TEST(f(20, -5) == 20 / -5);
			CAGE_TEST(f(-20, -5) == -20 / -5);
		}
		{
			CAGE_TESTCASE("invalid functions");
			CAGE_TEST_THROWN(inst->function<float(float, float)>("sum_invalid"));
			CAGE_TEST_THROWN([&]() { WasmFunction f = inst->function<float(double, double)>("sum_double"); }());
			CAGE_TEST_THROWN([&]() { WasmFunction f = inst->function<double(float, double)>("sum_double"); }());
			CAGE_TEST_THROWN([&]() { WasmFunction f = inst->function<double(double, float)>("sum_double"); }());
		}
		{
			CAGE_TESTCASE("division by zero inside wasm");
			WasmFunction f = inst->function<sint32(sint32, sint32)>("div_int32");
			CAGE_TEST_THROWN(f(10, 0));
		}
	}

	void testFunctionsWithBuffers()
	{
		CAGE_TESTCASE("functions with buffers");
		Holder<WasmModule> mod = newWasmModule(strings_wasm().cast<const char>());
		printModuleDetails(+mod);
		Holder<WasmInstance> inst = wasmInstantiate(mod.share());
		WasmFunction clear_string = inst->function<void()>("clear_string");
		WasmFunction generate_string = inst->function<void(uint32)>("generate_string");
		WasmFunction set_string = inst->function<void(WasmPtr addr, uint32 size)>("set_string");
		WasmFunction get_string = inst->function<WasmPtr()>("get_string");
		WasmFunction get_length = inst->function<uint32()>("get_length");
		WasmFunction print_string = inst->function<void()>("print_string");
		generate_string(20);
		print_string();
		CAGE_TEST(get_length() == 20);
		CAGE_TEST(testStr(+inst, get_string(), "ABCDEFGHIJKLMNOPQRST"));
		CAGE_TEST(inst->strLen(get_string() + WasmPtr(10)) == 10);
		CAGE_TEST(inst->strLen(get_string() + WasmPtr(20)) == 0);
		{
			auto buf = inst->allocate(30);
			buf.write("hello");
			set_string(buf.wasmAddr(), buf.size());
		}
		CAGE_TEST(get_length() == 5);
		CAGE_TEST(testStr(+inst, get_string(), "hello"));
		clear_string();
		CAGE_TEST(testStr(+inst, get_string(), ""));
		{
			CAGE_TESTCASE("invalid addresses");
			CAGE_TEST_THROWN(inst->native2wasm(&mod));
			CAGE_TEST_THROWN(inst->wasm2native(WasmPtr(1'000'000'000)));
			CAGE_TEST_THROWN(inst->strLen(WasmPtr(1'000'000'000)));
		}
		{
			CAGE_TESTCASE("invalid memory access inside wasm");
			CAGE_TEST_THROWN(set_string(WasmPtr(1'000'000'000), 32));
		}
	}

	void testCppObjectsLifetimes()
	{
		CAGE_TESTCASE("c++ objects lifetime");
		Holder<WasmModule> mod = newWasmModule(foo_wasm().cast<const char>());
		printModuleDetails(+mod);
		Holder<WasmInstance> inst = wasmInstantiate(mod.share());
		WasmFunction get_foo = inst->function<sint32()>("get_foo");
		WasmFunction set_foo = inst->function<void(sint32)>("set_foo");
		WasmFunction get_map = inst->function<sint32(sint32)>("get_map");
		WasmFunction set_map = inst->function<void(sint32, sint32)>("set_map");
		CAGE_TEST(get_foo() == 2);
		set_foo(123);
		CAGE_TEST(get_foo() == 123);
		CAGE_TEST(get_map(10) == 2); // previously non-existent key
		set_map(10, 100);
		WasmBuffer tmp = inst->allocate(12'000);
		set_map(20, 400);
		CAGE_TEST(get_map(10) == 100);
		CAGE_TEST(get_map(20) == 400);
		set_map(30, 900);
		CAGE_TEST(get_map(10) == 100);
		CAGE_TEST(get_map(20) == 400);
		CAGE_TEST(get_map(30) == 900);
	}

	void testMultipleInstantiations()
	{
		CAGE_TESTCASE("multiple instantiations of same module");
		Holder<WasmModule> mod = newWasmModule(strings_wasm().cast<const char>());
		Holder<WasmInstance> inst1 = wasmInstantiate(mod.share());
		Holder<WasmInstance> inst2 = wasmInstantiate(mod.share());
		WasmFunction gen1 = inst1->function<void(uint32)>("generate_string");
		WasmFunction gen2 = inst2->function<void(uint32)>("generate_string");
		WasmFunction get1 = inst1->function<WasmPtr()>("get_string");
		WasmFunction get2 = inst2->function<WasmPtr()>("get_string");
		CAGE_TEST(testStr(+inst1, get1(), ""));
		CAGE_TEST(testStr(+inst2, get2(), ""));
		gen1(5);
		gen2(10);
		CAGE_TEST(testStr(+inst1, get1(), "ABCDE"));
		CAGE_TEST(testStr(+inst2, get2(), "ABCDEFGHIJ"));
	}

	void testUnlinkedNativeFunction()
	{
		CAGE_TESTCASE("unlinked native functions");
		Holder<WasmModule> mod = newWasmModule(natives_wasm().cast<const char>());
		printModuleDetails(+mod);
		Holder<WasmInstance> inst = wasmInstantiate(mod.share());
		WasmFunction call1 = inst->function<void()>("cage_test_call1");
		CAGE_TEST_THROWN(call1());
	}

	void testLinkedNativeFunctions()
	{
		CAGE_TESTCASE("linked native functions");
		static uint32 fnc1cnt = 0, fnc2cnt = 0, fnc3cnt = 0;
		{
			Holder<WasmNatives> nats = newWasmNatives();
			nats->add(Delegate<void()>([&]() { fnc1cnt++; }), "cage_test_func1");
			nats->add(Delegate<uint32(uint32, uint64)>(
						  [&](uint32 a, uint64 b)
						  {
							  fnc2cnt += a == 42 && b == 13'000'000'000'123;
							  return a;
						  }),
				"cage_test_func2");
			nats->add(Delegate<void(WasmInstance *, WasmPtr)>(
						  [&](WasmInstance *inst, WasmPtr addr)
						  {
							  CAGE_TEST(inst);
							  CAGE_TEST(testStr(inst, addr, "hello"));
							  fnc3cnt++;
						  }),
				"cage_test_func3");
			nats->commit();
		}
		Holder<WasmModule> mod = newWasmModule(natives_wasm().cast<const char>());
		printModuleDetails(+mod);
		Holder<WasmInstance> inst = wasmInstantiate(mod.share());
		WasmFunction call1 = inst->function<void()>("cage_test_call1");
		WasmFunction call2a = inst->function<void()>("cage_test_call2a"); // calls cage_test_func2 with valid numbers
		WasmFunction call2b = inst->function<void()>("cage_test_call2b"); // calls cage_test_func2 with different numbers
		WasmFunction call3 = inst->function<void()>("cage_test_call3");
		CAGE_TEST(fnc1cnt == 0);
		CAGE_TEST(fnc2cnt == 0);
		CAGE_TEST(fnc3cnt == 0);
		call1();
		CAGE_TEST(fnc1cnt == 1);
		call1();
		CAGE_TEST(fnc1cnt == 2);
		call1();
		CAGE_TEST(fnc1cnt == 3);
		CAGE_TEST(fnc2cnt == 0);
		call2a();
		CAGE_TEST(fnc1cnt == 3);
		CAGE_TEST(fnc2cnt == 1);
		call2b();
		CAGE_TEST(fnc1cnt == 3);
		CAGE_TEST(fnc2cnt == 1);
		call3();
		CAGE_TEST(fnc3cnt == 1);
	}

	void testEmptyModule()
	{
		CAGE_TESTCASE("empty module");
		CAGE_TEST_THROWN(newWasmModule({}));
	}

	void testInThreads()
	{
		CAGE_TESTCASE("wasm in threads");

		struct Context
		{
			Holder<WasmModule> mod;
			Holder<WasmInstance> inst;
			WasmFunction<void()> call;
		};
		Context context;

		{
			Holder<Thread> t1 = newThread([&]() { context.mod = newWasmModule(natives_wasm().cast<const char>()); }, "t1");
			t1->wait();
		}
		{
			Holder<Thread> t2 = newThread([&]() { context.inst = wasmInstantiate(context.mod.share()); }, "t2");
			t2->wait();
		}
		{
			Holder<Thread> t3 = newThread([&]() { context.call = context.inst->function<void()>("cage_test_call1"); }, "t3");
			t3->wait();
		}
		{
			Holder<Thread> t4 = newThread([&]() { context.call(); }, "t4");
			t4->wait();
		}
	}

	void testExceptions()
	{
		CAGE_TESTCASE("wasm and exceptions");

		{
			Holder<WasmNatives> nats = newWasmNatives();
			nats->add(Delegate<void(WasmInstance *)>(
						  [&](WasmInstance *inst)
						  {
							  CAGE_TEST(inst);
							  CAGE_THROW_ERROR(Exception, "exception in first");
						  }),
				"callback_first");
			nats->commit();
		}

		Holder<WasmModule> mod = newWasmModule(exceptions_wasm().cast<const char>());

		{
			CAGE_TESTCASE("sanity_sum (1)");
			Holder<WasmInstance> inst = wasmInstantiate(mod.share());
			WasmFunction sanity_sum = inst->function<sint32(sint32, sint32)>("sanity_sum");
			CAGE_TEST(sanity_sum(13, 42) == (13 + 42));
		}

		{
			CAGE_TESTCASE("call_first");
			Holder<WasmInstance> inst = wasmInstantiate(mod.share());
			WasmFunction call_first = inst->function<void()>("call_first");
			CAGE_TEST_THROWN(call_first());
		}

		{
			CAGE_TESTCASE("print_msg");
			Holder<WasmInstance> inst = wasmInstantiate(mod.share());
			WasmFunction print_msg = inst->function<void(uint32)>("print_msg");
			CAGE_TEST_THROWN(print_msg(0));
		}

		{
			CAGE_TESTCASE("throwing");
			Holder<WasmInstance> inst = wasmInstantiate(mod.share());
			WasmFunction throwing = inst->function<void()>("throwing");
			CAGE_TEST_THROWN(throwing());
		}

		{
			CAGE_TESTCASE("sanity_sum (2)");
			Holder<WasmInstance> inst = wasmInstantiate(mod.share());
			WasmFunction sanity_sum = inst->function<sint32(sint32, sint32)>("sanity_sum");
			CAGE_TEST(sanity_sum(13, 42) == (13 + 42));
		}
	}
}

void testWasm()
{
	CAGE_TESTCASE("wasm");
	testSimpleFunctions();
	testFunctionsWithBuffers();
	testCppObjectsLifetimes();
	testMultipleInstantiations();
	testUnlinkedNativeFunction();
	testLinkedNativeFunctions();
	testEmptyModule();
	testInThreads();
	testExceptions();
}
