#pragma once

class PoolObject
{
public:
	virtual PoolObject *clone() const = 0;
	virtual void reset() = 0;
};
