#pragma once

namespace Internal::Common
{
	template<typename T, size_t N = 0>
	class TripleBuffer
	{
	public:
		using Buffer = T;

		TripleBuffer()
		{
			if constexpr (N)
			{
				for (auto& b : buffers)
					b.reserve(N);
			}
		}

		const Buffer& get()
		{
			read_index = m_front_index.load(std::memory_order_acquire);
			return buffers[read_index];
		}

		const Buffer get_copy()
		{
			read_index = m_front_index.load(std::memory_order_acquire);
			return buffers[read_index];
		}

		Buffer& begin_write()
		{
			return buffers[write_index];
		}

		void end_write()
		{
			m_front_index.store(write_index, std::memory_order_release);

			// rotate write index
			write_index = (write_index + 1) % 3;

			// avoid colliding with reader
			if (write_index == read_index)
				write_index = (write_index + 1) % 3;
		}

		void update(const Buffer& data)
		{
			auto& back = begin_write();
			back = data;
			end_write();
		}

		void update(Buffer&& data)
		{
			auto& back = begin_write();
			back = std::move(data);
			end_write();
		}

		size_t size() const
		{
			if constexpr (N)
			{
				return get().size();
			}
			return 0;
		}

		bool empty() const
		{
			if constexpr (N)
			{
				return get().empty();
			}
			return true;
		}

		bool has_data() const
		{
			return !empty();
		}

	private:
		std::array<Buffer, 3> buffers{};

		std::atomic<int> m_front_index{ 0 };
		int read_index = 0;
		int write_index = 1;
	};

	inline static void PrintVector(std::string prefix, SDK::FVector vector)
	{
		std::cout << prefix << ":\t"
			<< vector.X << " "
			<< vector.Y << " "
			<< vector.Z << " "
			<< std::endl;
	}

	inline static void PrintRotator(std::string prefix, SDK::FRotator rotator)
	{
		std::cout << prefix << ":\t"
			<< rotator.Yaw << " "
			<< rotator.Pitch << " "
			<< rotator.Roll << " "
			<< std::endl;
	}

	inline static void PrintPtr(std::string prefix, uintptr_t addr)
	{
		std::cout << prefix << ":\t0x" << std::hex << addr << std::dec << "\n";
	}

	inline static bool IsValidPtr(uintptr_t addr)
	{
		return (addr > 0x0000001000000000 && addr < 0x00007FFFFFFFFFFF);
	}

	std::wstring StringToWString(const std::string& str)
	{
		std::wstring wstr;
		size_t size;
		wstr.resize(str.length());
		mbstowcs_s(&size, &wstr[0], wstr.size() + 1, str.c_str(), str.size());
		return wstr;
	}

	std::string WStringToString(const std::wstring& wstr)
	{
		std::string str;
		size_t size;
		str.resize(wstr.length());
		wcstombs_s(&size, &str[0], str.size() + 1, wstr.c_str(), wstr.size());
		return str;
	}

	inline static void SleepShort(float milliseconds)
	{

		static bool once = true;
		if (once) {
			ULONG actualResolution;
			ZwSetTimerResolution(1, true, &actualResolution);
			once = false;
		}

		LARGE_INTEGER interval;
		interval.QuadPart = -1 * (int)(milliseconds * 10000.0f);
		NtDelayExecution(false, &interval);
	}
}