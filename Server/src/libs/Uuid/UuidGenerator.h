#pragma once
#include <boost/uuid/uuid.hpp>
#include <boost/uuid/uuid_generators.hpp>
#include <boost/uuid/uuid_io.hpp>
#include <string>
#include <mutex>

class UuidGenerator {
public:
	UuidGenerator() = default;
	~UuidGenerator() = default;

	std::string GenerateUuid() {
		std::lock_guard<std::mutex> lock(m_generatorMutex);
		boost::uuids::uuid uuid = m_generator();

		return boost::uuids::to_string(uuid);
	}

private:
	std::mutex m_generatorMutex;
	boost::uuids::random_generator m_generator;
};