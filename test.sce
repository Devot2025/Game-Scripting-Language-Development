using::event<"test1">;
using::dl_sys<"link/libsce_math">;
name EVENT2{
	obj player_name = "JOHN";
	obj health = 200;
	obj attack = 20;
	obj get_health(){
		return health;
	}
	obj get_health(obj i){
		return i;
	}
}
name MATH{
	obj sin(obj r) link libsce_math::sce_sin;
	obj exp(obj r) link libsce_math::sce_exp;
}
name EVENT1{
	obj tp = __open__("TEST1.txt", "w");
	obj ts = {1,2,3,4,5};
	obj u = 0;
	obj func(obj t2){
		t2();
		return ::EVENT2;
	}
	obj func1(obj h){
		return __write__(stdout, h + 1);
	}
	obj func2(){
		obj t = fld::u;
		println(t);
		return %func;
	}
	obj func3(){
		@ ZERO DIVIDE
		obj t4 = vec3(1.0) / 0.0;
		println("DEBUG");
		return 1;
	}
	obj func4(obj u) ope +{
		println("OK!");
		return 1+u;
	}
	start{
		obj t3 = %EVENT2::get_health;
		obj t2 = ::EVENT1;
		u = t2 + func3();
		u += func4(1) + t3();
		println("DEBUG:"+u);
		ts.append(func2());
		obj t1 = ts[ts.size() - 1];
		t1 = t1(%func3);
		obj sum = 1 + 1 + t1::get_health();
		println(sum);
		for(obj i = 0; i < ts.size() - 1; ++i){
			sum += ts[i] * i;
		}
		println(MATH::sin(1.0));
		println(MATH::exp(2.0));
		println(System::os_name);
	}
}
