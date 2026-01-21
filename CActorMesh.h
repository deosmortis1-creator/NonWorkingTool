#pragma once
#include "s_ptr.h"
#include <iostream>
#include "math_structs.h"
#include <list>














namespace S4League
{
	class CActorMesh : s_ptr
	{
	public:
		virtual ~CActorMesh();

		virtual void function8() = 0;
		virtual void function9() = 0;
		virtual void function10() = 0;
		virtual void function11() = 0;
		virtual void function12() = 0;
		virtual void function13() = 0;
		virtual void function14() = 0;
		virtual void function15() = 0;
		virtual void function16() = 0;
		virtual void function17() = 0;
		virtual void function18() = 0;
		virtual void function19() = 0;
		virtual void function20() = 0;
		virtual void function21() = 0;
		virtual void function22() = 0;
		virtual void Function23() = 0;
		virtual void log_name_show() = 0;
		virtual void Function25() = 0;
		virtual void Function26() = 0;
		virtual void Function27() = 0;
		virtual void Function28() = 0;
		virtual void Function29() = 0;
		virtual void Function30() = 0;
		virtual void Function31() = 0;
		virtual std::string get_name() = 0;
		virtual void set_name() = 0;
		virtual void get_parent() = 0;
		virtual void set_parent() = 0;
		virtual void get_root() = 0;
		virtual void get_root_rtti() = 0;
		virtual void function38() = 0;
		virtual void anything_children() = 0;
		virtual void anything_children_2() = 0;
		virtual void children_and_parent() = 0;
		virtual void find() = 0;
		virtual void get_children() = 0;
		virtual void function44() = 0;
		virtual CActorMesh* get_bone_by_name(const char* name) = 0;
		virtual void get_bones_by_string(char*, char*) = 0;
		virtual void get_bone_by_string(char*) = 0;
		virtual void get_by_string(char*, char*) = 0;
		virtual void get_by_string(char*, uint32_t*) = 0;

		std::int32_t scene_type = 0;
		char pad_01[0x04];

		vec3 Position;
		vec4 Rotation;
		vec3 scale;
		vec4 matrix4_4[4];
		std::string name;
		CActorMesh* parent;
		std::list<CActorMesh*> child;
		char pad_0x02[0x0C];
		bool isVisible;
	};
}