#version 330 core

in vec3 fragNormal;
in vec3 fragColor;

uniform int isDamaged;
uniform float time;

out vec4 out_color;

void main() {
	vec3 color = vec3(0.1, 0.1, 0.1);

	if (isDamaged == 1) { 
		float f = abs(sin(time * 20.0));
		color = mix(vec3(1.0, 0.0, 0.0), vec3(1.0), f);
	}

	out_color = vec4(color, 1.0);
}