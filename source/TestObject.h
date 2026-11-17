#include <eng.h>

class TestObject : public engine::GameObject
{
public:
	TestObject();

	void Update(float deltaTime) override;
};