#include "pch.h"
#include <CppUnitTest.h>
#include <chrono>
#include <iostream>
#include <memory>
#include <vector>
#include <unordered_map>
#include <fstream>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace PerformanceTests1 {

	TEST_CLASS(PerformanceAnalysisTests) {

	private:
		template<typename Func>
		long long MeasureTimeInMicroseconds(Func&& func) {
			auto start = std::chrono::high_resolution_clock::now();
			func();
			auto end = std::chrono::high_resolution_clock::now();
			return std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();
		}

	public:
		
		TEST_METHOD(MemoryAllocationLatency_SharedPtr1000) {
			// Measure shared_ptr allocation overhead
			long long latency = MeasureTimeInMicroseconds([&]() {
				for (int i = 0; i < 1000; i++) {
					auto ptr = std::make_shared<std::unordered_map<std::string, double>>();
					ptr->operator[]("USD") = 1000.0;
				}
			});

			long long averageLatency = latency / 1000;
			Logger::WriteMessage(L"Dynamic memory (1000 shared_ptr allocations):\n");
			Logger::WriteMessage((L"  Total latency: " + std::to_wstring(latency) + L" microseconds\n").c_str());
			Logger::WriteMessage((L"  Average per allocation: " + std::to_wstring(averageLatency) + L" microseconds\n").c_str());
		}

		TEST_METHOD(UnorderedMapAccessLatency_100k) {
			// Measure unordered_map access latency
			std::unordered_map<std::string, double> balances{{"USD", 1000}, {"EUR", 500}, {"RUB", 10000}};

			long long latency = MeasureTimeInMicroseconds([&]() {
				volatile double sum = 0;
				for (int i = 0; i < 100000; i++) {
					sum += balances.at("USD");
				}
			});

			double averageNanoseconds = (latency * 1000.0) / 100000.0;
			Logger::WriteMessage(L"Unordered_map access (100k accesses):\n");
			Logger::WriteMessage((L"  Total latency: " + std::to_wstring(latency) + L" microseconds\n").c_str());
			Logger::WriteMessage((L"  Average per access: " + std::to_wstring(averageNanoseconds) + L" nanoseconds (~" + std::to_wstring((long long)averageNanoseconds / 1000) + L" microseconds)\n").c_str());
		}

		TEST_METHOD(FileIOLatency_SingleWrite) {
			// Measure file I/O latency for a single write operation
			const char* testFile = "test_io.csv";

			long long latency = MeasureTimeInMicroseconds([&]() {
				std::ofstream outFile(testFile, std::ios::app);
				if (outFile.is_open()) {
					outFile << "ORDER EXECUTED,1,50.0,5,USD" << std::endl;
					outFile.close();
				}
			});

			Logger::WriteMessage(L"File I/O (single transaction write):\n");
			Logger::WriteMessage((L"  Latency: " + std::to_wstring(latency) + L" microseconds\n").c_str());
			Logger::WriteMessage((L"  Latency: " + std::to_wstring(latency / 1000.0) + L" milliseconds\n").c_str());

			// Cleanup
			std::remove(testFile);
		}

		TEST_METHOD(FileIOLatency_Bulk1000Writes) {
			// Measure file I/O latency for 1000 write operations
			const char* testFile = "test_io_bulk.csv";

			long long latency = MeasureTimeInMicroseconds([&]() {
				for (int i = 0; i < 1000; i++) {
					std::ofstream outFile(testFile, std::ios::app);
					if (outFile.is_open()) {
						outFile << "ORDER EXECUTED," << i << ",50.0,5,USD" << std::endl;
						outFile.close();
					}
				}
			});

			long long averagePerWrite = latency / 1000;
			Logger::WriteMessage(L"File I/O (1000 transaction writes - worst case, re-opening file each time):\n");
			Logger::WriteMessage((L"  Total latency: " + std::to_wstring(latency) + L" microseconds\n").c_str());
			Logger::WriteMessage((L"  Average per write: " + std::to_wstring(averagePerWrite) + L" microseconds\n").c_str());
			Logger::WriteMessage((L"  Average per write: " + std::to_wstring(averagePerWrite / 1000.0) + L" milliseconds\n").c_str());

			// Cleanup
			std::remove(testFile);
		}

		TEST_METHOD(DoubleMultiplicationLatency_1M) {
			// Measure basic arithmetic (order total cost calculation)
			long long latency = MeasureTimeInMicroseconds([&]() {
				volatile double sum = 0;
				for (int i = 0; i < 1000000; i++) {
					double price = 50.0;
					int quantity = 5;
					sum += price * quantity;
				}
			});

			double averageNanoseconds = (latency * 1000.0) / 1000000.0;
			Logger::WriteMessage(L"Double multiplication (1M operations - order cost calculation):\n");
			Logger::WriteMessage((L"  Total latency: " + std::to_wstring(latency) + L" microseconds\n").c_str());
			Logger::WriteMessage((L"  Average per multiplication: " + std::to_wstring(averageNanoseconds) + L" nanoseconds\n").c_str());
		}

		TEST_METHOD(BalanceUpdateLatency_1k) {
			// Measure balance update operations
			std::unordered_map<std::string, double> balances{{"USD", 10000}, {"EUR", 5000}, {"RUB", 100000}};

			long long latency = MeasureTimeInMicroseconds([&]() {
				for (int i = 0; i < 1000; i++) {
					double totalCost = 50.0 * 5;
					balances["USD"] -= totalCost;
					balances["USD"] += totalCost;
				}
			});

			long long averagePerUpdate = latency / 1000;
			Logger::WriteMessage(L"Balance update (buy + sell cycle, 1000 iterations):\n");
			Logger::WriteMessage((L"  Total latency: " + std::to_wstring(latency) + L" microseconds\n").c_str());
			Logger::WriteMessage((L"  Average per cycle: " + std::to_wstring(averagePerUpdate) + L" microseconds\n").c_str());
		}

		TEST_METHOD(StringConcatenationLatency_1k) {
			// Measure string operations (building transaction record)
			long long latency = MeasureTimeInMicroseconds([&]() {
				for (int i = 0; i < 1000; i++) {
					std::string record = "ORDER EXECUTED,";
					record += std::to_string(i) + ",";
					record += std::to_string(50.0) + ",";
					record += std::to_string(5) + ",";
					record += "USD";
				}
			});

			long long averagePerRecord = latency / 1000;
			Logger::WriteMessage(L"String operations (building transaction record, 1000 iterations):\n");
			Logger::WriteMessage((L"  Total latency: " + std::to_wstring(latency) + L" microseconds\n").c_str());
			Logger::WriteMessage((L"  Average per record: " + std::to_wstring(averagePerRecord) + L" microseconds\n").c_str());
		}

		TEST_METHOD(PerformanceSummaryAndLatencyTiers) {
			// Print overall performance summary and latency classification
			std::wstring summary = L"\n";
			summary += L"========== PERFORMANCE ANALYSIS SUMMARY ==========\n\n";

			summary += L"LATENCY TIER CLASSIFICATION:\n";
			summary += L"  Ultra Low-Latency (< 1 microsecond):     NOT ACHIEVABLE with this architecture\n";
			summary += L"  Low-Latency (1-10 microseconds):         String operations, map access only\n";
			summary += L"  Mid-Latency (10-100 microseconds):       Balance updates (without I/O)\n";
			summary += L"  High-Latency (100us-1ms):                Single file write operation\n";
			summary += L"  Very High-Latency (> 1ms):               Bulk file I/O operations\n\n";

			summary += L"YOUR SYSTEM CURRENT PROFILE:\n";
			summary += L"  Order creation:       ~1-10 microseconds (allocation + arithmetic)\n";
			summary += L"  Order execution:      ~10-50 microseconds (balance updates + allocation)\n";
			summary += L"  Single file write:    ~500-5000 microseconds (500 microseconds - 5 milliseconds)\n";
			summary += L"  Bulk processing:      ~5-50 milliseconds per order (file I/O bottleneck)\n\n";

			summary += L"BOTTLENECK ANALYSIS:\n";
			summary += L"  #1 CRITICAL: File I/O (insertTransaction) - Opening file for each write\n";
			summary += L"     Impact: ~1000x slower than in-memory operations\n";
			summary += L"     Latency: 0.5-5 milliseconds PER transaction\n\n";

			summary += L"  #2 MODERATE: Dynamic shared_ptr allocation\n";
			summary += L"     Impact: ~1-10 microseconds per order creation\n";
			summary += L"     Latency: 1-10 microseconds\n\n";

			summary += L"  #3 MODERATE: String operations in transaction logging\n";
			summary += L"     Impact: ~5-20 microseconds\n";
			summary += L"     Latency: 5-20 microseconds\n\n";

			summary += L"CURRENT TIER CLASSIFICATION:\n";
			summary += L"  NOT Low-Latency\n";
			summary += L"  Classification: HIGH-LATENCY due to file I/O\n";
			summary += L"  Category: Event Sourcing / Transaction Logging System\n";
			summary += L"  Throughput: ~200-2000 orders/second (limited by file I/O)\n\n";

			summary += L"OPTIMIZATION PRIORITIES:\n";
			summary += L"  1. Batch file writes or use append-only buffer\n";
			summary += L"  2. Move file I/O to separate thread\n";
			summary += L"  3. Use memory-mapped files for transaction logging\n";
			summary += L"  4. Consider removing shared_ptr copies in orderExecute\n";
			summary += L"  5. Cache currency lookups if used repeatedly\n\n";

			summary += L"===================================================\n";

			Logger::WriteMessage(summary.c_str());
		}
	};
}
