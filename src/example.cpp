#include "example.h"

using namespace godot;

void godot::Example::set_count(int count)
{
	this->count = count;
}

int godot::Example::get_count() const
{
	return count;
}

void godot::Example::set_flag(Flag flag)
{
	this->flag = flag;
}

Example::Flag godot::Example::get_flag() const
{
	return flag;
}

void godot::Example::example_method()
{
	count++;
	print_line("Example method called " + itos(count) + " times.");
	emit_signal("example_signal");
}

void godot::Example::_bind_methods()
{
	BIND_ENUM_CONSTANT(FLAG_A);
	BIND_ENUM_CONSTANT(FLAG_B);

	BIND_CONSTANT(FLAG_C);

	ClassDB::bind_method(D_METHOD("set_count", "count"), &Example::set_count);
	ClassDB::bind_method(D_METHOD("get_count"), &Example::get_count);
	ClassDB::bind_method(D_METHOD("set_flag", "flag"), &Example::set_flag);
	ClassDB::bind_method(D_METHOD("get_flag"), &Example::get_flag);
	ClassDB::bind_method(D_METHOD("example_method"), &Example::example_method);

	ADD_SIGNAL(MethodInfo("example_signal"));

	ADD_GROUP("example", "");
	ADD_PROPERTY(PropertyInfo(Variant::INT, "flag", PROPERTY_HINT_ENUM, "FLAG_A,FLAG_B"), "set_flag", "get_flag");

	ADD_PROPERTY(PropertyInfo(Variant::INT, "count", PROPERTY_HINT_NONE, "", PROPERTY_USAGE_NONE), "set_count", "get_count");

}

godot::Example::Example()
{
	print_line("Example constructor called.");
}

godot::Example::~Example()
{
	print_line("Example destructor called.");
}
