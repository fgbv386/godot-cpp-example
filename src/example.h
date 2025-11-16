#ifndef EXAMPLE_H
#define EXAMPLE_H

#include <godot_cpp/core/binder_common.hpp>
#include <godot_cpp/classes/node.hpp>
#include <godot_cpp/core/print_string.hpp>

namespace godot {

class Example : public Node{
	GDCLASS(Example, Node)
protected:
	static void _bind_methods();
public:
	Example();
	~Example();
public:
	enum Flag {
		FLAG_A=1,
		FLAG_B=2,
		FLAG_C=3
	};
public:
	int count = 0;
	void set_count(int count);
	int get_count() const;
	Flag flag = FLAG_A;
	void set_flag(Flag flag);
	Flag get_flag() const;
public:
	void example_method();


};

}
VARIANT_ENUM_CAST(godot::Example::Flag);

#endif // TEST_PLUGIN_H