#version 330 core

in vec3 fragNormal;
in vec3 fragPos;

uniform vec3 light_position;
uniform vec3 eye_position;

uniform float material_kd;
uniform float material_ks;
uniform int material_shininess;

uniform vec3 object_color;

uniform int isDamaged;
uniform float time;

out vec4 out_color;

void main() {
	vec3 N = normalize(fragNormal);
    vec3 L = normalize(light_position - fragPos);
	vec3 V = normalize(eye_position - fragPos);
	vec3 R = reflect(-L, N);

	float diffuse = max(dot(N, L), 0.0);
	float specular = 0.0;

	if (diffuse > 0.0) {
		specular = pow(max(dot(R, V), 0.0), float(material_shininess));
	}

	vec3 color = object_color;

	if (isDamaged == 1) {
		float flicker = (sin(time * 20.0) + 1.0) * 0.5;
		color = mix(vec3(1.0, 0.0, 0.0), vec3(1.0, 1.0, 1.0), flicker);
	}

	vec3 ambient = 0.25 * color;

	vec3 finalColor = ambient + material_kd * diffuse * color + material_ks * specular * vec3(1.0);

	out_color = vec4(finalColor, 1.0);
}