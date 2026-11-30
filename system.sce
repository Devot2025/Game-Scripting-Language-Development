obj stdout  = __open__(0);
obj stdin   = __open__(1);
obj stderr  = __open__(2);
obj __IN_A = '\o';
obj __IN_N = '\n';
obj __DBG_OUT_STR__ = ">> ";
obj print(obj s){
	return __write__(stdout, s);
}
obj println(obj s){
	return __write__(stdout, __DBG_OUT_STR__ + s + "\n");
}
obj scan(){
	return __read__(stdin, '\n');
}
name System{
	obj os_name = __os__();
	obj print(obj s){
		return __write__(stdout, s);
	}
}