#pragma once

#include "crstl/config.h"
#include "crstl/crstldef.h"
#include "crstl/bit.h"
#include "crstl/forward_declarations.h"
#include "crstl/utility/memory_ops.h"
#include "crstl/utility/constructor_utils.h"

// crstl::bitset
//
// Replacement for std::bitset
//
// Functions like any or equality operators don't attempt to early out or the optimizer isn't able to unroll the common cases of 1 or 2 words
// If we ever end up using really large bitset we can consider an alternative implementation based on the number of words
//
// - There are extra functions not present in the standard such as
//   - find_first_zero(): returns the index of the first free zero in the bitset
//   - find_first_one():  returns the index of the first free one in the bitset
//   - get(i):       same as operator [i]
//   - get_word(i):  gets the ith word from this bitset
//   - size_words(): gets the number of words that this bitset is comprised of

crstl_module_export namespace crstl
{
	template<size_t BitCount, typename WordType>
	class bitset
	{
	public:

		typedef WordType word_type;

		static const size_t kBitCount         = BitCount;
		static const size_t kBitsPerWord      = sizeof(word_type) * 8;
		static const size_t kBitsPerWordMask  = kBitsPerWord - 1; // Used as modulo for words
		static const size_t kBitsPerWordShift =                   // How many bits to shift for this word type
			(kBitsPerWord == 8) ? 3 :
			(kBitsPerWord == 16) ? 4 :
			(kBitsPerWord == 32) ? 5 :
			(kBitsPerWord == 64) ? 6 : 7;
		static const size_t kWordCount       = (BitCount + kBitsPerWord - 1) / kBitsPerWord;       // How many words we need to store the number of bits
		static const size_t kLastWordBits    = kBitCount - (kWordCount - 1) * kBitsPerWord;        // How many bits in the last word

		static const word_type kMaxWordValue    = word_type(~word_type(0));                        // Maximum value of this word type
		static const word_type kLastWordBitMask = kMaxWordValue >> (kBitsPerWord - kLastWordBits); // Mask for those "leftover" bits in the last word

		// Hold reference to a bit, so that we can do the [ ] operator
		struct bit_reference
		{
			word_type& bit_word;
			size_t bit_index;

			bit_reference(word_type& bit_word, size_t bit_index) : bit_word(bit_word), bit_index(bit_index) {}

			bit_reference(const bit_reference& r)
				: bit_word(r.bit_word)
				, bit_index(r.bit_index)
			{}

			bit_reference& operator = (bool value)
			{
				if (value)
				{
					bit_word |= ((word_type)1 << bit_index);
				}
				else
				{
					bit_word &= ~((word_type)1 << bit_index);
				}

				return *this;
			}

			bit_reference& operator = (const bit_reference& r)
			{
				// If the bit in the input reference is set, set the bit in the current reference
				// Else, unset the bit
				if (r.bit_word & ((word_type)1 << r.bit_index))
				{
					bit_word |= ((word_type)1 << bit_index);
				}
				else
				{
					bit_word &= ~((word_type)1 << bit_index);
				}

				return *this;
			}

			operator bool () const
			{
				return (bit_word & ((word_type)1 << bit_index)) != 0;
			}
		};

		bitset()
		{
			reset();
		}

		bitset(ctor_no_initialize_e) {}

		bitset(word_type v)
		{
			crstl_constexpr_if(kWordCount > 1)
			{
				reset();
			}

			m_data[0] = v;

			// Set bits in last word to 0 if necessary
			crstl_constexpr_if((kBitCount & kBitsPerWordMask) != 0)
			{
				m_data[0] &= kLastWordBitMask;
			}
		}

		bool all() const
		{
			return (count() == size());
		}

		bool any() const
		{
			word_type result = 0;

			for (size_t w = 0; w < kWordCount; ++w)
			{
				result |= m_data[w];
			}

			return result != 0;
		}

		size_t count() const
		{
			size_t n = 0;

			for (size_t w = 0; w < kWordCount; ++w)
			{
				n += (size_t)crstl::popcount(m_data[w]);
			}

			return n;
		}

		size_t find_first_one() const
		{
			for (size_t w = 0; w < kWordCount; ++w)
			{
				const word_type word = m_data[w];

				if (word != 0)
				{
					const size_t index = w * kBitsPerWord + crstl::firstbitlow_nonzero(word);

					// Handle the case where we've not got a number of bits not the multiple of the word size
					return index < kBitCount ? index : size_t(-1);
				}
			}

			// Return an invalid value if we never found a zero
			return size_t(-1);
		}

		size_t find_first_zero() const
		{
			for (size_t w = 0; w < kWordCount; ++w)
			{
				const word_type negated_word = static_cast<word_type>(~m_data[w]);

				if (negated_word != 0)
				{
					// Finding a set bit when we've negated the data is the same as finding a zero
					const size_t index = w * kBitsPerWord + crstl::firstbitlow_nonzero(negated_word);

					// Handle the case where we've not got a number of bits not the multiple of the word size
					return index < kBitCount ? index : size_t(-1);
				}
			}

			// Return an invalid value if we never found a zero
			return size_t(-1);
		}

		bitset& flip()
		{
			for (size_t w = 0; w < kWordCount; ++w)
			{
				m_data[w] = ~m_data[w];
			}

			trim();

			return *this;
		}

		bitset& flip(size_t i)
		{
			crstl_assert(i < BitCount);

			if (m_data[i >> kBitsPerWordShift] & ((word_type)1 << (i & kBitsPerWordMask)))
			{
				m_data[i >> kBitsPerWordShift] &= ~((word_type)1 << (i & kBitsPerWordMask));
			}
			else
			{
				m_data[i >> kBitsPerWordShift] |= ((word_type)1 << (i & kBitsPerWordMask));
			}

			return *this;
		}

		//-------------------
		// Accessor Functions
		//-------------------

		bit_reference get(size_t i)
		{
			crstl_assert(i < kBitCount);
			return bit_reference(m_data[i >> kBitsPerWordShift], (i & kBitsPerWordMask));
		}

		bool get(size_t i) const
		{
			crstl_assert(i < kBitCount);
			return (m_data[i >> kBitsPerWordShift] & ((word_type)1 << i)) != 0;
		}

		word_type& get_word(size_t i)
		{
			crstl_assert(i < kWordCount);
			return m_data[i];
		}

		word_type get_word(size_t i) const
		{
			crstl_assert(i < kWordCount);
			return m_data[i];
		}

		bool none() const
		{
			return !any();
		}

		void reset()
		{
			memory_set(m_data, 0, sizeof(m_data));
		}

		bitset& set()
		{
			memory_set(m_data, 0xff, sizeof(m_data));
			trim();
			return *this;
		}

		bitset& set(size_t i, bool value = true)
		{
			crstl_assert(i < BitCount);

			if (value)
			{
				m_data[i >> kBitsPerWordShift] |= ((word_type)1 << (i & kBitsPerWordMask));
			}
			else
			{
				m_data[i >> kBitsPerWordShift] &= ~((word_type)1 << (i & kBitsPerWordMask));
			}
			
			return *this;
		}

		// Number of bits
		size_t size() const
		{
			return kBitCount;
		}

		// Number of words
		size_t size_words() const
		{
			return kWordCount;
		}

		bool test(size_t i) const
		{
			crstl_assert(i < BitCount);
			return (m_data[i >> kBitsPerWordShift] & ((word_type)1 << (i & kBitsPerWordMask))) != 0;
		}

		//------------------
		// Bitwise Operators
		//------------------

		bitset operator & (const bitset& other)
		{
			bitset result(ctor_no_initialize);

			for (size_t i = 0; i < kWordCount; ++i)
			{
				result.m_data[i] = m_data[i] & other.m_data[i];
			}

			return result;
		}

		bitset operator | (const bitset& other)
		{
			bitset result(ctor_no_initialize);

			for (size_t i = 0; i < kWordCount; ++i)
			{
				result.m_data[i] = m_data[i] | other.m_data[i];
			}

			return result;
		}

		bitset operator ^ (const bitset& other)
		{
			bitset result(ctor_no_initialize);

			for (size_t i = 0; i < kWordCount; ++i)
			{
				result.m_data[i] = m_data[i] ^ other.m_data[i];
			}

			return result;
		}

		bitset operator ~() const
		{
			bitset result(ctor_no_initialize);

			for (size_t i = 0; i < kWordCount; ++i)
			{
				result.m_data[i] = ~m_data[i];
			}

			return result;
		}

		bitset& operator &= (const bitset& other)
		{
			for (size_t i = 0; i < kWordCount; ++i)
			{
				m_data[i] &= other.m_data[i];
			}

			return *this;
		}

		bitset& operator |= (const bitset& other)
		{
			for (size_t i = 0; i < kWordCount; ++i)
			{
				m_data[i] |= other.m_data[i];
			}

			return *this;
		}

		bitset& operator ^= (const bitset& other)
		{
			for (size_t i = 0; i < kWordCount; ++i)
			{
				m_data[i] ^= other.m_data[i];
			}

			return *this;
		}

		//-------------------
		// Accessor Operators
		//-------------------

		bit_reference operator[](size_t i)
		{
			crstl_assert(i < BitCount);
			return bit_reference(m_data[i >> kBitsPerWordShift], (i & kBitsPerWordMask));
		}

		bool operator[](size_t i) const
		{
			crstl_assert(i < BitCount);
			return (m_data[i >> kBitsPerWordShift] & ((word_type)1 << i)) != 0;
		}

		//---------------------
		// Comparison Operators
		//---------------------

		bool operator == (const bitset& other) const
		{
			bool result = true;

			for (size_t w = 0; w < kWordCount; ++w)
			{
				result &= (m_data[w] == other.m_data[w]);
			}

			return result;
		}

		bool operator != (const bitset& other) const
		{
			bool result = false;

			for (size_t w = 0; w < kWordCount; ++w)
			{
				result |= (m_data[w] != other.m_data[w]);
			}

			return result;
		}

	private:

		void trim()
		{
			// Set bits in last word to 0 if necessary
			crstl_constexpr_if((kBitCount & kBitsPerWordMask) != 0)
			{
				m_data[kWordCount - 1] &= kLastWordBitMask;
			}
		}

		word_type m_data[kWordCount];
	};
};