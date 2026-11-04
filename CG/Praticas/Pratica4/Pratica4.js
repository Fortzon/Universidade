import * as THREE from 'three';
import { OrbitControls } from 'three/addons/controls/OrbitControls.js';

export default function main(container_id) {
    // Elemento HTML com o modelo gráfico
    const container = document.getElementById(container_id);
    container.width = 512;
    container.height = 512;

    // Construtor (Renderer) do modelo gráfico
    const renderer = new THREE.WebGLRenderer({ alpha: true });
    renderer.setPixelRatio(window.devicePixelRatio);
    renderer.setSize(
        container.width,
        container.height);
    renderer.setClearColor("khaki", 0.25);
    // Ligar elemento <-> construtor
    container.appendChild(renderer.domElement);

    // Câmara para observar o modelo
    const camera = new THREE.PerspectiveCamera(
        35,       // abertura
        container.width / container.height,  // proporção largura/altura
        0.1,      // corte perto
        10000     // corte longe
    );
    camera.position.set(-2.5, 0, 20);

    // Controlos da câmara
    const controls = new OrbitControls(
        camera,
        renderer.domElement);

    // Cena do modelo (raiz)
    const scene = new THREE.Scene();
    // Orientar a câmara para a cena
    camera.lookAt(scene.position);

    // Uma geometria (caixa)
    let geometry = new THREE.CylinderGeometry(0.2,0.2, 5);
    // Um material (cor)
    let material = new THREE.MeshLambertMaterial({ color: "red" });
    // Um objecto gráfico (geometria + material)
    let mesh = new THREE.Mesh(geometry, material);
    // Ligar cena <-> objecto gráfica
    mesh.position.set(1,0,0)
    mesh.rotateZ(1.57);
    scene.add(mesh);

    geometry = new THREE.CylinderGeometry(0.2,0.2, 5);
    material = new THREE.MeshLambertMaterial({ color: "green" });
    mesh = new THREE.Mesh(geometry, material);
    mesh.position.set(1,0,0)
    mesh.rotateX(1.57);
    scene.add(mesh);

    geometry = new THREE.CylinderGeometry(0.2,0.2, 5);
    material = new THREE.MeshLambertMaterial({ color: "blue" });
    mesh = new THREE.Mesh(geometry, material);
    mesh.position.set(1,0,0)
    scene.add(mesh);

    // Uma luz
    const light = new THREE.AmbientLight("white");
    // Ligar cena <-> luz
    scene.add(light);

    // Processo da animação
    function animate() {
        controls.update();					// Atualizar os controlos
        mesh.rotation.y += 0.01;			// Atualizar o modelo
        renderer.render(scene, camera);		// Construir a cena atualizada
    }

    renderer.setAnimationLoop(animate);	// Ligar animação <-> construtor
}